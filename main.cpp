// "Nightmare Realm" - chip swap puzzle.
// Win32 window + GDI rendering. The game logic lives in
// Game / Specification / Array2D (no Windows types).
//
// Compatible with both MSVC and MinGW (CLion):
//  - PtInRect is called with a RECT pointer (MinGW signature)
//  - DrawTextW is passed a non-const RECT
//  - only message-box icon flags defined by both toolchains are used
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>

#include <cstddef>

#include "Game.h"

using namespace Gdiplus;

// ------------------------------------------------------------------ layout
constexpr int kCellSize = 100;
constexpr int kGap = 1;
constexpr int kChipInset = 5;
constexpr int kChipSize = kCellSize - 2 * kChipInset;
constexpr int kBoardX = 50;
constexpr int kBoardY = 100;
constexpr std::size_t kCols = Game::kBoardSize;
constexpr int kPitch = kCellSize + kGap;
constexpr int kBoardPx = static_cast<int>(kCols) * kPitch - kGap;
constexpr int kTargetY = 5;
constexpr int kButtonX = 50;
constexpr int kButtonY = kBoardY + kBoardPx + 20;
constexpr int kButtonW = 170;
constexpr int kButtonH = 40;
constexpr int kClientW = kBoardX + kBoardPx + kBoardX;
constexpr int kClientH = kButtonY + kButtonH + 26;

// ----------------------------------------------------------------- palette
constexpr COLORREF kBackgroundColor = RGB(0xE0, 0xE0, 0xE0);
constexpr COLORREF kChip1Color = RGB(0xFF, 0xEB, 0x3B);
constexpr COLORREF kChip2Color = RGB(0xFF, 0xA7, 0x26);
constexpr COLORREF kChip3Color = RGB(0xE6, 0x4A, 0x19);
constexpr COLORREF kBlockColor = RGB(0x42, 0x42, 0x42);
constexpr COLORREF kSelectionColor = RGB(0xD3, 0x2F, 0x2F);
constexpr COLORREF kButtonColor = RGB(0xBF, 0xD4, 0xF6);

Game game;

// ----------------------------------------------------------------- helpers
RECT cellRect(Cell c) {
    const int x = kBoardX + c.col * kPitch;
    const int y = kBoardY + c.row * kPitch;
    return RECT{x, y, x + kCellSize, y + kCellSize};
}

RECT buttonRect() {
    return RECT{kButtonX, kButtonY, kButtonX + kButtonW, kButtonY + kButtonH};
}

COLORREF colorForValue(int value) {
    switch (value) {
        case kChip1: return kChip1Color;
        case kChip2: return kChip2Color;
        case kChip3: return kChip3Color;
        case kBlock: return kBlockColor;
        default: return kBackgroundColor;
    }
}

Cell cellAtPoint(POINT p) {
    for (int row = 0; row < static_cast<int>(kCols); ++row) {
        for (int col = 0; col < static_cast<int>(kCols); ++col) {
            const RECT r = cellRect(Cell{row, col});
            if (PtInRect(&r, p)) return Cell{row, col};
        }
    }
    return Cell{-1, -1};
}

void drawChip(HDC hdc, int x, int y, COLORREF color) {
    const HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(DC_PEN));
    HBRUSH brush = CreateSolidBrush(color);
    const HGDIOBJ oldBrush = SelectObject(hdc, brush);
    RoundRect(hdc, x, y, x + kChipSize, y + kChipSize, 30, 30);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
}

void drawCell(HDC hdc, int x, int y, COLORREF color) {
    const HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(DC_PEN));
    HBRUSH brush = CreateSolidBrush(color);
    const HGDIOBJ oldBrush = SelectObject(hdc, brush);
    Rectangle(hdc, x, y, x + kCellSize, y + kCellSize);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    drawChip(hdc, x + kChipInset, y + kChipInset, color);
}

// ------------------------------------------------------------------- paint
void onPaint(HDC hdc) {
    const auto& board = game.board();
    const auto& rules = game.rules();

    // Target row: which chip belongs to each column.
    for (std::size_t col = 0; col < rules.targetByColumn.size(); ++col) {
        const int target = rules.targetByColumn[col];
        if (target == kSkipColumn) continue;
        const int x = kBoardX + static_cast<int>(col) * kPitch + kChipInset;
        drawChip(hdc, x, kTargetY, colorForValue(target));
    }

    // Board.
    for (std::size_t row = 0; row < board.rows(); ++row) {
        for (std::size_t col = 0; col < board.cols(row); ++col) {
            const Cell c{static_cast<int>(row), static_cast<int>(col)};
            const int x = kBoardX + static_cast<int>(col) * kPitch;
            const int y = kBoardY + static_cast<int>(row) * kPitch;
            drawCell(hdc, x, y, colorForValue(board.valueAt(c)));
        }
    }

    // Selection highlight.
    if (game.hasSelection()) {
        const RECT r = cellRect(game.selectedCell());
        HPEN pen = CreatePen(PS_SOLID, 4, kSelectionColor);
        const HGDIOBJ oldPen = SelectObject(hdc, pen);
        const HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, r.left + 2, r.top + 2, r.right - 2, r.bottom - 2);
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }

    // "New game" button (RECT must be non-const: DrawTextW takes LPRECT).
    {
        RECT r = buttonRect();
        const HGDIOBJ oldPen = SelectObject(hdc, GetStockObject(DC_PEN));
        HBRUSH brush = CreateSolidBrush(kButtonColor);
        const HGDIOBJ oldBrush = SelectObject(hdc, brush);
        RoundRect(hdc, r.left, r.top, r.right, r.bottom, 12, 12);
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(brush);
        SetBkMode(hdc, TRANSPARENT);
        DrawTextW(hdc, L"\u041D\u043E\u0432\u0430\u044F \u0438\u0433\u0440\u0430", -1, &r,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    // Move counter.
    {
        wchar_t text[64];
        wsprintfW(text, L"\u0425\u043E\u0434\u044B: %d", static_cast<int>(game.moves()));
        RECT r{kButtonX + kButtonW + 30, kButtonY, kClientW - 20, kButtonY + kButtonH};
        SetBkMode(hdc, TRANSPARENT);
        DrawTextW(hdc, text, -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
}

// ------------------------------------------------------------------- input
void handleClick(HWND hWnd, POINT clientPoint) {
    if (game.won()) return;

    const RECT br = buttonRect();
    if (PtInRect(&br, clientPoint)) {
        game.newLevel();
        InvalidateRect(hWnd, nullptr, FALSE);
        return;
    }

    const Cell c = cellAtPoint(clientPoint);
    if (c.row < 0) return; // clicked outside of the board

    switch (game.clickCell(c)) {
        case ClickResult::Won: {
            wchar_t text[128];
            wsprintfW(text,
                L"\u041F\u043E\u0437\u0434\u0440\u0430\u0432\u043B\u044F\u0435\u043C \u0441 \u041F\u043E\u0431\u0435\u0434\u043E\u0439! "
                L"\u0425\u043E\u0434\u043E\u0432: %d",
                static_cast<int>(game.moves()));
            MessageBoxW(hWnd, L"\u041F\u043E\u0431\u0435\u0434\u0430!", text, MB_OK | MB_ICONINFORMATION);
            PostMessageW(hWnd, WM_CLOSE, 0, 0);
            return;
        }
        case ClickResult::Stuck:
            MessageBoxW(
                hWnd,
                L"\u0425\u043E\u0434\u043E\u0432 \u043D\u0435\u0442",
                L"\u041D\u0430 \u0434\u043E\u0441\u043A\u0435 \u043D\u0435\u0442 \u0434\u043E\u0441\u0442\u0443\u043F\u043D\u044B\u0445 \u0445\u043E\u0434\u043E\u0432.\n"
                L"\u041D\u0430\u0436\u043C\u0438\u0442\u0435 \u043D\u0430 \u00AB\u041D\u043E\u0432\u0430\u044F \u0438\u0433\u0440\u0430\u00BB, \u0447\u0442\u043E\u0431\u044B \u043F\u043E\u043B\u0443\u0447\u0438\u0442\u044C \u043D\u043E\u0432\u044B\u0439 \u0443\u0440\u043E\u0432\u0435\u043D\u044C.",
                MB_OK | MB_ICONEXCLAMATION);
            return;
        default:
            break;
    }
    InvalidateRect(hWnd, nullptr, FALSE);
}

// ------------------------------------------------------------------ window
LRESULT CALLBACK wndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

INT WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, INT nCmdShow) {
    SetProcessDPIAware();

    GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken = 0;
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = wndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(kBackgroundColor);
    wc.lpszClassName = L"NightmareRealmGame";
    RegisterClassExW(&wc);

    RECT windowRect{0, 0, kClientW, kClientH};
    AdjustWindowRect(&windowRect, WS_OVERLAPPEDWINDOW, FALSE);
    const int width = windowRect.right - windowRect.left;
    const int height = windowRect.bottom - windowRect.top;

    HWND hWnd = CreateWindowExW(
        0, L"NightmareRealmGame", L"Nightmare Realm",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, width, height,
        nullptr, nullptr, hInstance, nullptr);
    if (hWnd == nullptr) return 1;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    GdiplusShutdown(gdiplusToken);
    return static_cast<INT>(msg.wParam);
}

LRESULT CALLBACK wndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT ps = {};
            HDC hdc = BeginPaint(hWnd, &ps);
            onPaint(hdc);
            EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_LBUTTONDOWN: {
            // Click coordinates arrive in lParam (client area) -
            // no GetCursorPos / magic offsets needed.
            const POINT p{LOWORD(lParam), HIWORD(lParam)};
            handleClick(hWnd, p);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(hWnd, message, wParam, lParam);
    }
}
