// GUI_Main.cpp - Win32 GUI front-end for the team Spell Checker project.
// Replaces Main.cpp (Member 5's console menu) and uses the team's own classes:
//   Trie.h (M1), Dictionary.h (M2), SpellChecker.h (M3), Suggester.h/.cpp (M4).
//
// Visual Studio: exclude Main.cpp from the build, add this file, keep Suggester.cpp.
// Put dictionary.txt in the project folder (or next to the .exe).

#include <windows.h>
#include <commctrl.h>
#include <algorithm>
#include <string>
#include <vector>

#include "Dictionary.h"
#include "SpellChecker.h"
#include "Suggester.h"

#ifdef _MSC_VER
#pragma comment(linker, "/SUBSYSTEM:WINDOWS")
#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

enum {
    ID_WORD = 101, ID_CHECK, ID_ADD, ID_AUTO, ID_SUGG,
    ID_TEXT, ID_CHECKTEXT, ID_RESULTS, ID_LOAD, ID_VIEW, ID_DICTLIST
};

// The team's objects (SpellChecker / Suggester hold references to the Dictionary).
static Dictionary   g_dict;
static SpellChecker g_checker(g_dict);
static Suggester    g_suggester(g_dict);

static std::string g_dictPath = "dictionary.txt";
static bool g_loaded = false;
static HWND hWord, hStatus, hAuto, hSugg, hText, hResults, hInfo, hAddBtn;
static HFONT hFont, hBold;
static HWND hViewer = nullptr, hDictList = nullptr;
static std::vector<std::string> g_words;   // snapshot shown in the dictionary viewer

static std::string getText(HWND h) {
    int n = GetWindowTextLengthA(h);
    std::string s(n + 1, '\0');
    GetWindowTextA(h, &s[0], n + 1);
    s.resize(n);
    return s;
}
static std::string trim(std::string s) {
    while (!s.empty() && isspace((unsigned char)s.back())) s.pop_back();
    while (!s.empty() && isspace((unsigned char)s.front())) s.erase(s.begin());
    return s;
}
static void setFont(HWND h, HFONT f) { SendMessageA(h, WM_SETFONT, (WPARAM)f, TRUE); }
static void addLine(HWND lb, const std::string& s) { SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)s.c_str()); }
static void clearList(HWND lb) { SendMessageA(lb, LB_RESETCONTENT, 0, 0); }

static std::string exeDir() {
    char buf[MAX_PATH];
    GetModuleFileNameA(nullptr, buf, MAX_PATH);
    std::string p(buf);
    size_t i = p.find_last_of("\\/");
    return i == std::string::npos ? "" : p.substr(0, i + 1);
}

static bool tryLoad(const std::string& path) {
    std::ifstream probe(path);
    if (!probe) return false;
    probe.close();
    if (g_dict.loadDictionary(path)) { g_dictPath = path; g_loaded = true; return true; }
    return false;
}

static bool autoLoad() {
    const char* rel[] = { "", "..\\", "..\\..\\", "ConsoleApplication14\\", "..\\ConsoleApplication14\\" };
    std::string dir = exeDir();
    for (auto r : rel) {
        if (tryLoad(std::string(r) + "dictionary.txt")) return true;
        if (tryLoad(dir + r + "dictionary.txt")) return true;
    }
    return false;
}

static void browseDictionary(HWND owner) {
    char file[MAX_PATH] = "";
    OPENFILENAMEA ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = "Text files (*.txt)\0*.txt\0All files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = "Select dictionary.txt";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (GetOpenFileNameA(&ofn) && !tryLoad(file))
        MessageBoxA(owner, "Could not read any words from that file.", "Spell Checker", MB_ICONWARNING);
}

// ---- Menu option 3: display all dictionary words (virtual list, handles 50,000+ words) ----
static void refreshViewer() {
    if (!hViewer) return;
    g_words = g_dict.getAllWords();
    SendMessageA(hDictList, LB_SETCOUNT, (WPARAM)g_words.size(), 0);
    std::string t = "Dictionary words (" + std::to_string(g_words.size()) + ") - double-click a word to use it";
    SetWindowTextA(hViewer, t.c_str());
}

LRESULT CALLBACK ViewerProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        hDictList = CreateWindowExA(WS_EX_CLIENTEDGE, "LISTBOX", "",
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY | LBS_NODATA | LBS_OWNERDRAWFIXED,
            0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_DICTLIST, GetModuleHandle(nullptr), nullptr);
        return 0;
    case WM_SIZE:
        MoveWindow(hDictList, 0, 0, LOWORD(lp), HIWORD(lp), TRUE);
        return 0;
    case WM_MEASUREITEM: {
        MEASUREITEMSTRUCT* m = (MEASUREITEMSTRUCT*)lp;
        m->itemHeight = 22;
        return TRUE;
    }
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT* d = (DRAWITEMSTRUCT*)lp;
        if (d->itemID == (UINT)-1) return TRUE;
        bool sel = (d->itemState & ODS_SELECTED) != 0;
        FillRect(d->hDC, &d->rcItem, GetSysColorBrush(sel ? COLOR_HIGHLIGHT : COLOR_WINDOW));
        SetBkMode(d->hDC, TRANSPARENT);
        SetTextColor(d->hDC, GetSysColor(sel ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
        HGDIOBJ old = SelectObject(d->hDC, hFont);
        if (d->itemID < g_words.size()) {
            RECT r = d->rcItem;
            r.left += 8;
            DrawTextA(d->hDC, g_words[d->itemID].c_str(), -1, &r, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_NOPREFIX);
        }
        SelectObject(d->hDC, old);
        return TRUE;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == ID_DICTLIST && HIWORD(wp) == LBN_DBLCLK) {
            int i = (int)SendMessageA(hDictList, LB_GETCURSEL, 0, 0);
            if (i != LB_ERR && (size_t)i < g_words.size()) {
                SetWindowTextA(hWord, g_words[i].c_str());
                SendMessageA(hWord, EM_SETSEL, (WPARAM)g_words[i].size(), (LPARAM)g_words[i].size());
                SetFocus(GetParent(hwnd) ? GetParent(hwnd) : hWord);
                SetForegroundWindow(GetParent(hwnd));
            }
        }
        return 0;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        hViewer = nullptr;
        hDictList = nullptr;
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

static void openViewer(HWND owner) {
    if (!g_loaded) return;
    if (hViewer) { refreshViewer(); SetForegroundWindow(hViewer); return; }
    RECT r;
    GetWindowRect(owner, &r);
    hViewer = CreateWindowA("SpellCheckerDictViewer", "Dictionary", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                            r.right + 8, r.top, 340, 600, owner, nullptr, GetModuleHandle(nullptr), nullptr);
    refreshViewer();
}

static void updateInfo() {
    std::string s = g_loaded ? ("Dictionary loaded: " + std::to_string(g_dict.getWordCount()) + " words")
                             : "No dictionary loaded - click 'Load dictionary...'";
    SetWindowTextA(hInfo, s.c_str());
    refreshViewer();
}

// Live update for the single-word box (menu options 2, 6 and 7 of the console app).
static void onWordChanged() {
    std::string w = trim(getText(hWord));
    clearList(hAuto);
    clearList(hSugg);
    EnableWindow(hAddBtn, FALSE);

    if (!g_loaded) { SetWindowTextA(hStatus, "Load a dictionary first."); return; }
    if (w.empty()) { SetWindowTextA(hStatus, "Type a word to check it."); return; }

    for (const auto& m : g_suggester.autoComplete(w, 20)) addLine(hAuto, m);

    if (g_checker.isWordCorrect(w)) {
        SetWindowTextA(hStatus, ("\"" + w + "\" is spelled correctly.").c_str());
    } else {
        SetWindowTextA(hStatus, ("\"" + w + "\" is NOT in the dictionary.").c_str());
        EnableWindow(hAddBtn, TRUE);
        auto sug = g_suggester.suggestCorrections(w, 15);
        std::string lw = w;
        for (auto& c : lw) c = (char)tolower((unsigned char)c);
        for (const auto& s : sug)
            addLine(hSugg, s + "   (edit distance " + std::to_string(Suggester::editDistance(lw, s)) + ")");
        if (sug.empty()) addLine(hSugg, "(no suggestions found)");
    }
}

// Menu option 1: add a word to the dictionary (appended to dictionary.txt).
static void onAddWord(HWND hwnd) {
    std::string w = trim(getText(hWord));
    if (w.empty() || !g_loaded) return;
    if (g_dict.addWord(w, g_dictPath)) {
        updateInfo();
        onWordChanged();
    } else {
        MessageBoxA(hwnd, "Could not add that word (use English letters a-z only).", "Spell Checker", MB_ICONWARNING);
    }
}

// Menu option 5: check a whole text and show suggestions.
static void onCheckText() {
    clearList(hResults);
    if (!g_loaded) { addLine(hResults, "Load a dictionary first."); return; }
    SpellCheckResult r = g_checker.checkText(getText(hText));
    std::string summary = std::to_string(r.words.size()) + " words checked, " +
                          std::to_string(r.correctCount()) + " correct, " +
                          std::to_string(r.incorrectCount()) + " incorrect";
    if (r.ignoredCount) summary += ", " + std::to_string(r.ignoredCount) + " ignored (digits)";
    addLine(hResults, summary + ".");
    auto wrong = r.uniqueIncorrectWords();
    if (wrong.empty() && !r.words.empty()) addLine(hResults, "No spelling mistakes found.");
    for (const auto& w : wrong) {
        auto sug = g_suggester.suggestCorrections(w, 3);
        std::string line = w + "  ->  ";
        if (sug.empty()) line += "(no suggestions)";
        for (size_t i = 0; i < sug.size(); i++) line += (i ? ", " : "") + sug[i];
        addLine(hResults, line);
    }
}

static void pickFromList(HWND lb) {
    int sel = (int)SendMessageA(lb, LB_GETCURSEL, 0, 0);
    if (sel == LB_ERR) return;
    char buf[512];
    SendMessageA(lb, LB_GETTEXT, sel, (LPARAM)buf);
    std::string s(buf);
    size_t sp = s.find(' ');
    if (sp != std::string::npos) s = s.substr(0, sp);
    if (s.empty() || s[0] == '(') return;
    SetWindowTextA(hWord, s.c_str());
    SendMessageA(hWord, EM_SETSEL, (WPARAM)s.size(), (LPARAM)s.size());
    SetFocus(hWord);
}

static HWND mk(const char* cls, const char* txt, DWORD style, int x, int y, int w, int h, HWND p, int id, DWORD ex = 0) {
    HWND c = CreateWindowExA(ex, cls, txt, WS_CHILD | WS_VISIBLE | style, x, y, w, h, p, (HMENU)(INT_PTR)id, GetModuleHandle(nullptr), nullptr);
    setFont(c, hFont);
    return c;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        hFont = CreateFontA(-16, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        hBold = CreateFontA(-16, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");

        hInfo = mk("STATIC", "", SS_LEFT, 20, 12, 460, 22, hwnd, 0);
        mk("BUTTON", "View dictionary", BS_PUSHBUTTON | WS_TABSTOP, 490, 8, 170, 28, hwnd, ID_VIEW);
        mk("BUTTON", "Load dictionary...", BS_PUSHBUTTON | WS_TABSTOP, 680, 8, 170, 28, hwnd, ID_LOAD);

        HWND l1 = mk("STATIC", "Check a word", SS_LEFT, 20, 48, 300, 22, hwnd, 0); setFont(l1, hBold);
        hWord = mk("EDIT", "", ES_AUTOHSCROLL | WS_TABSTOP, 20, 76, 470, 30, hwnd, ID_WORD, WS_EX_CLIENTEDGE);
        mk("BUTTON", "Check", BS_DEFPUSHBUTTON | WS_TABSTOP, 500, 76, 80, 30, hwnd, ID_CHECK);
        hAddBtn = mk("BUTTON", "Add to dictionary", BS_PUSHBUTTON | WS_TABSTOP, 590, 76, 260, 30, hwnd, ID_ADD);
        hStatus = mk("STATIC", "", SS_LEFT, 20, 114, 830, 22, hwnd, 0);

        HWND l2 = mk("STATIC", "Auto-complete (double-click to use)", SS_LEFT, 20, 146, 400, 22, hwnd, 0); setFont(l2, hBold);
        HWND l3 = mk("STATIC", "Suggestions (double-click to use)", SS_LEFT, 440, 146, 400, 22, hwnd, 0); setFont(l3, hBold);
        hAuto = mk("LISTBOX", "", LBS_NOTIFY | WS_VSCROLL | WS_TABSTOP, 20, 172, 410, 170, hwnd, ID_AUTO, WS_EX_CLIENTEDGE);
        hSugg = mk("LISTBOX", "", LBS_NOTIFY | WS_VSCROLL | WS_TABSTOP, 440, 172, 410, 170, hwnd, ID_SUGG, WS_EX_CLIENTEDGE);

        HWND l4 = mk("STATIC", "Check a sentence or text", SS_LEFT, 20, 356, 400, 22, hwnd, 0); setFont(l4, hBold);
        hText = mk("EDIT", "", ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL | WS_TABSTOP, 20, 382, 410, 190, hwnd, ID_TEXT, WS_EX_CLIENTEDGE);
        mk("BUTTON", "Check text", BS_PUSHBUTTON | WS_TABSTOP, 20, 580, 120, 30, hwnd, ID_CHECKTEXT);
        HWND l5 = mk("STATIC", "Misspelled words and suggestions (double-click to use)", SS_LEFT, 440, 356, 410, 22, hwnd, 0); setFont(l5, hBold);
        hResults = mk("LISTBOX", "", LBS_NOTIFY | WS_VSCROLL | WS_HSCROLL, 440, 382, 410, 228, hwnd, ID_RESULTS, WS_EX_CLIENTEDGE);

        autoLoad();
        updateInfo();
        onWordChanged();
        SetFocus(hWord);
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_WORD: if (HIWORD(wp) == EN_CHANGE) onWordChanged(); break;
        case ID_CHECK: onWordChanged(); break;
        case ID_ADD: onAddWord(hwnd); break;
        case ID_CHECKTEXT: onCheckText(); break;
        case ID_VIEW: openViewer(hwnd); break;
        case ID_LOAD: browseDictionary(hwnd); updateInfo(); onWordChanged(); break;
        case ID_AUTO: case ID_SUGG: case ID_RESULTS:
            if (HIWORD(wp) == LBN_DBLCLK) pickFromList((HWND)lp);
            break;
        }
        return 0;
    case WM_CTLCOLORSTATIC:
        if ((HWND)lp == hStatus) {
            std::string s = getText(hStatus);
            HDC dc = (HDC)wp;
            SetBkMode(dc, TRANSPARENT);
            if (s.find("NOT in") != std::string::npos) SetTextColor(dc, RGB(190, 30, 30));
            else if (s.find("correctly") != std::string::npos) SetTextColor(dc, RGB(20, 130, 50));
            else SetTextColor(dc, RGB(90, 90, 90));
            return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
        }
        break;
    case WM_DESTROY:
        DeleteObject(hFont); DeleteObject(hBold);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int show) {
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_STANDARD_CLASSES };
    InitCommonControlsEx(&icc);

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = "SpellCheckerGUI";
    RegisterClassA(&wc);

    WNDCLASSA vc = {};
    vc.lpfnWndProc = ViewerProc;
    vc.hInstance = hInst;
    vc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    vc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    vc.lpszClassName = "SpellCheckerDictViewer";
    RegisterClassA(&vc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT r = { 0, 0, 870, 630 };
    AdjustWindowRect(&r, style, FALSE);
    HWND w = CreateWindowA("SpellCheckerGUI", "Spell Checker", style, CW_USEDEFAULT, CW_USEDEFAULT,
                           r.right - r.left, r.bottom - r.top, nullptr, nullptr, hInst, nullptr);
    ShowWindow(w, show);
    UpdateWindow(w);

    MSG m;
    while (GetMessage(&m, nullptr, 0, 0)) {
        if (!IsDialogMessage(w, &m)) { TranslateMessage(&m); DispatchMessage(&m); }
    }
    return (int)m.wParam;
}
