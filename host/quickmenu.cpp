// Menu layout and theme modified for the Duelists of the Roses PC build, December 2026.
#include "quickmenu.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace quickmenu {
namespace {

// The font: 5 x 8 pixels per letter, printable ASCII (32 to 126), drawn for this project (no font file, no licence to carry). One letter a
// line, its 8 rows from the top separated by spaces, '#' a lit pixel. Capitals and digits use rows 0 to 6; row 7 is for the tails of
// g, j, p, q, y and the comma.
constexpr const char *kFont[95] = {
    "..... ..... ..... ..... ..... ..... ..... .....",  // space
    "..#.. ..#.. ..#.. ..#.. ..#.. ..... ..#.. .....",  // !
    ".#.#. .#.#. ..... ..... ..... ..... ..... .....",  // "
    ".#.#. .#.#. ##### .#.#. ##### .#.#. .#.#. .....",  // #
    "..#.. .#### #.#.. .###. ..#.# ####. ..#.. .....",  // $
    "##... ##..# ...#. ..#.. .#... #..## ...## .....",  // %
    ".##.. #..#. #.#.. .#... #.#.# #..#. .##.# .....",  // &
    "..#.. ..#.. ..... ..... ..... ..... ..... .....",  // '
    "...#. ..#.. .#... .#... .#... ..#.. ...#. .....",  // (
    ".#... ..#.. ...#. ...#. ...#. ..#.. .#... .....",  // )
    "..... ..#.. #.#.# .###. #.#.# ..#.. ..... .....",  // *
    "..... ..#.. ..#.. ##### ..#.. ..#.. ..... .....",  // +
    "..... ..... ..... ..... ..... .##.. ..#.. .#...",  // ,
    "..... ..... ..... ##### ..... ..... ..... .....",  // -
    "..... ..... ..... ..... ..... .##.. .##.. .....",  // .
    "..... ....# ...#. ..#.. .#... #.... ..... .....",  // /
    ".###. #...# #..## #.#.# ##..# #...# .###. .....",  // 0
    "..#.. .##.. ..#.. ..#.. ..#.. ..#.. .###. .....",  // 1
    ".###. #...# ....# ...#. ..#.. .#... ##### .....",  // 2
    "##### ...#. ..#.. ...#. ....# #...# .###. .....",  // 3
    "...#. ..##. .#.#. #..#. ##### ...#. ...#. .....",  // 4
    "##### #.... ####. ....# ....# #...# .###. .....",  // 5
    "..##. .#... #.... ####. #...# #...# .###. .....",  // 6
    "##### ....# ...#. ..#.. .#... .#... .#... .....",  // 7
    ".###. #...# #...# .###. #...# #...# .###. .....",  // 8
    ".###. #...# #...# .#### ....# ...#. .##.. .....",  // 9
    "..... .##.. .##.. ..... .##.. .##.. ..... .....",  // :
    "..... .##.. .##.. ..... .##.. ..#.. .#... .....",  // ;
    "...#. ..#.. .#... #.... .#... ..#.. ...#. .....",  // <
    "..... ..... ##### ..... ##### ..... ..... .....",  // =
    ".#... ..#.. ...#. ....# ...#. ..#.. .#... .....",  // >
    ".###. #...# ....# ...#. ..#.. ..... ..#.. .....",  // ?
    ".###. #...# ....# .##.# #.#.# #.#.# .###. .....",  // @
    ".###. #...# #...# ##### #...# #...# #...# .....",  // A
    "####. #...# #...# ####. #...# #...# ####. .....",  // B
    ".###. #...# #.... #.... #.... #...# .###. .....",  // C
    "####. #...# #...# #...# #...# #...# ####. .....",  // D
    "##### #.... #.... ####. #.... #.... ##### .....",  // E
    "##### #.... #.... ####. #.... #.... #.... .....",  // F
    ".###. #...# #.... #.### #...# #...# .#### .....",  // G
    "#...# #...# #...# ##### #...# #...# #...# .....",  // H
    ".###. ..#.. ..#.. ..#.. ..#.. ..#.. .###. .....",  // I
    "..### ...#. ...#. ...#. ...#. #..#. .##.. .....",  // J
    "#...# #..#. #.#.. ##... #.#.. #..#. #...# .....",  // K
    "#.... #.... #.... #.... #.... #.... ##### .....",  // L
    "#...# ##.## #.#.# #.#.# #...# #...# #...# .....",  // M
    "#...# #...# ##..# #.#.# #..## #...# #...# .....",  // N
    ".###. #...# #...# #...# #...# #...# .###. .....",  // O
    "####. #...# #...# ####. #.... #.... #.... .....",  // P
    ".###. #...# #...# #...# #.#.# #..#. .##.# .....",  // Q
    "####. #...# #...# ####. #.#.. #..#. #...# .....",  // R
    ".#### #.... #.... .###. ....# ....# ####. .....",  // S
    "##### ..#.. ..#.. ..#.. ..#.. ..#.. ..#.. .....",  // T
    "#...# #...# #...# #...# #...# #...# .###. .....",  // U
    "#...# #...# #...# #...# #...# .#.#. ..#.. .....",  // V
    "#...# #...# #...# #.#.# #.#.# #.#.# .#.#. .....",  // W
    "#...# #...# .#.#. ..#.. .#.#. #...# #...# .....",  // X
    "#...# #...# .#.#. ..#.. ..#.. ..#.. ..#.. .....",  // Y
    "##### ....# ...#. ..#.. .#... #.... ##### .....",  // Z
    ".###. .#... .#... .#... .#... .#... .###. .....",  // [
    "..... #.... .#... ..#.. ...#. ....# ..... .....",  // backslash
    ".###. ...#. ...#. ...#. ...#. ...#. .###. .....",  // ]
    "..#.. .#.#. #...# ..... ..... ..... ..... .....",  // ^
    "..... ..... ..... ..... ..... ..... ##### .....",  // _
    ".#... ..#.. ..... ..... ..... ..... ..... .....",  // `
    "..... ..... .###. ....# .#### #...# .#### .....",  // a
    "#.... #.... #.##. ##..# #...# #...# ####. .....",  // b
    "..... ..... .###. #.... #.... #...# .###. .....",  // c
    "....# ....# .##.# #..## #...# #...# .#### .....",  // d
    "..... ..... .###. #...# ##### #.... .###. .....",  // e
    "..##. .#..# .#... ###.. .#... .#... .#... .....",  // f
    "..... ..... .#### #...# #...# .#### ....# .###.",  // g
    "#.... #.... #.##. ##..# #...# #...# #...# .....",  // h
    "..#.. ..... .##.. ..#.. ..#.. ..#.. .###. .....",  // i
    "...#. ..... ..##. ...#. ...#. ...#. #..#. .##..",  // j
    "#.... #.... #..#. #.#.. ##... #.#.. #..#. .....",  // k
    ".##.. ..#.. ..#.. ..#.. ..#.. ..#.. .###. .....",  // l
    "..... ..... ##.#. #.#.# #.#.# #.#.# #.#.# .....",  // m
    "..... ..... #.##. ##..# #...# #...# #...# .....",  // n
    "..... ..... .###. #...# #...# #...# .###. .....",  // o
    "..... ..... ####. #...# #...# ####. #.... #....",  // p
    "..... ..... .#### #...# #...# .#### ....# ....#",  // q
    "..... ..... #.##. ##..# #.... #.... #.... .....",  // r
    "..... ..... .###. #.... .###. ....# ####. .....",  // s
    ".#... .#... ###.. .#... .#... .#..# ..##. .....",  // t
    "..... ..... #...# #...# #...# #..## .##.# .....",  // u
    "..... ..... #...# #...# #...# .#.#. ..#.. .....",  // v
    "..... ..... #...# #...# #.#.# #.#.# .#.#. .....",  // w
    "..... ..... #...# .#.#. ..#.. .#.#. #...# .....",  // x
    "..... ..... #...# #...# #...# .#### ....# .###.",  // y
    "..... ..... ##### ...#. ..#.. .#... ##### .....",  // z
    "...#. ..#.. ..#.. .#... ..#.. ..#.. ...#. .....",  // {
    "..#.. ..#.. ..#.. ..#.. ..#.. ..#.. ..#.. .....",  // |
    ".#... ..#.. ..#.. ...#. ..#.. ..#.. .#... .....",  // }
    "..... ..... .#... #.#.# ...#. ..... ..... .....",  // ~
};

constexpr int kVisibleRows = 11;  // lines of the keys page shown at once; the page scrolls
constexpr int kKeysPageChars = 58;

constexpr std::uint32_t rgba(int r, int g, int b, int a) {
    return static_cast<std::uint32_t>(r) | static_cast<std::uint32_t>(g) << 8 | static_cast<std::uint32_t>(b) << 16 | static_cast<std::uint32_t>(a) << 24;
}
constexpr std::uint32_t kPanel = rgba(28, 16, 36, 248), kFrame = rgba(176, 136, 52, 255), kTitle = rgba(255, 210, 92, 255),
                        kText = rgba(244, 232, 200, 255), kBar = rgba(142, 24, 40, 255), kBarText = rgba(255, 244, 214, 255),
                        kDim = rgba(160, 142, 160, 255), kInner = rgba(46, 26, 50, 255), kButton = rgba(70, 40, 40, 255),
                        kGold = rgba(255, 210, 92, 255), kLit = rgba(255, 236, 150, 255);

struct Canvas {
    Picture &p;
    void fill(int x, int y, int w, int h, std::uint32_t color) {
        const int x0 = std::max(0, x), y0 = std::max(0, y), x1 = std::min(p.width, x + w), y1 = std::min(p.height, y + h);
        for (int j = y0; j < y1; ++j) std::fill(p.rgba.begin() + j * p.width + x0, p.rgba.begin() + j * p.width + x1, color);
    }
    // one letter is 5 x 8 pixels of the font, each `s` x `s` screen pixels; a letter is 6 font pixels wide with its gap
    void text(int x, int y, int s, const std::string &line, std::uint32_t color) {
        for (unsigned char c : line) {
            const char *glyph = kFont[(c >= 32 && c <= 126 ? c : '?') - 32];
            for (int row = 0; row < 8; ++row)
                for (int col = 0; col < 5; ++col)
                    if (glyph[row * 6 + col] == '#') fill(x + col * s, y + row * s, s, s, color);
            x += 6 * s;
        }
    }
};

}  // namespace

std::vector<Menu::Item> Menu::items() const {
    std::vector<Item> list{Item::tabs};
    if (tab_ == 0) {
        list.insert(list.end(), {Item::resolution, Item::widescreen, Item::fullscreen});
        if (renderer_entry_) list.push_back(Item::renderer);
        if (picture_entries_) list.insert(list.end(), {Item::look, Item::sharp, Item::overscan});
    } else if (tab_ == 1) {
        list.push_back(Item::change_keys);
    }
    list.insert(list.end(), {Item::resume, Item::save, Item::load, Item::quit, Item::about});
    return list;
}

Command Menu::command_of(Item item) {
    switch (item) {
    case Item::resolution: return Command::scale;
    case Item::widescreen: return Command::widescreen;
    case Item::fullscreen: return Command::fullscreen;
    case Item::renderer: return Command::renderer;
    case Item::look: return Command::look;
    case Item::sharp: return Command::sharp_2d;
    case Item::overscan: return Command::overscan;
    case Item::change_keys: return Command::change_keys;
    case Item::resume: return Command::resume;
    case Item::save: return Command::save;
    case Item::load: return Command::load;
    case Item::quit: return Command::quit;
    default: return Command::none;
    }
}

void Menu::select_item(Item item) {
    const std::vector<Item> list = items();
    for (std::size_t i = 0; i < list.size(); ++i)
        if (list[i] == item) selected_ = static_cast<int>(i);
}

void Menu::next_tab(int delta) {
    if (page_ != Page::main) return;
    quit_armed_ = false;
    tab_ = (tab_ + delta + 2) % 2;
    selected_ = 0;
}

bool Menu::sideways(int delta) {
    if (page_ != Page::main) return false;
    const Item item = items()[selected_];
    if (item == Item::tabs) {
        next_tab(delta);
        return true;
    }
    if (item >= Item::resume) {
        move(delta);
        return true;
    }
    return false;
}

int Menu::count() const { return page_ == Page::keys ? key_rows_ + 2 : static_cast<int>(items().size()); }

void Menu::fit() {
    const int shown = std::min(key_rows_, kVisibleRows);
    if (selected_ < key_rows_) {
        if (selected_ < top_) top_ = selected_;
        if (selected_ >= top_ + shown) top_ = selected_ - shown + 1;
    }
    top_ = std::clamp(top_, 0, std::max(0, key_rows_ - shown));
}

bool Menu::back() {
    if (page_ != Page::keys) return false;
    page_ = Page::main;
    selected_ = main_selected_;
    capturing_ = false;
    defaults_armed_ = false;
    return true;
}

void Menu::open() {
    open_ = true;
    quit_armed_ = false;
    page_ = Page::main;
    capturing_ = false;
    defaults_armed_ = false;
    top_ = 0;
    tab_ = 0;
    select_item(Item::resume);  // always starts on Resume, so Enter right after opening gives the game back
}

void Menu::move(int delta) {
    quit_armed_ = false;
    defaults_armed_ = false;
    const int n = count();
    selected_ = (selected_ + delta % n + n) % n;
    if (page_ == Page::keys) fit();
}

Command Menu::choose() {
    if (page_ == Page::keys) {
        if (selected_ < key_rows_) {
            capturing_ = true;
            return Command::key_edit;
        }
        if (selected_ == key_rows_) {
            if (!defaults_armed_) {
                defaults_armed_ = true;  // asks once
                return Command::none;
            }
            defaults_armed_ = false;
            return Command::key_defaults;
        }
        back();
        return Command::none;
    }
    if (items()[selected_] == Item::about) {  // shows the license notice; again: back to Display
        tab_ = tab_ == 2 ? 0 : 2;
        quit_armed_ = false;
        select_item(Item::about);
        return Command::none;
    }
    const Command c = command_of(items()[selected_]);
    if (c == Command::change_keys) {
        main_selected_ = selected_;
        page_ = Page::keys;
        selected_ = 0;
        top_ = 0;
        capturing_ = false;
        defaults_armed_ = false;
        return c;
    }
    if (c != Command::quit) return c;
    if (quit_armed_) return c;
    quit_armed_ = true;  // asks once
    return Command::none;
}

Command Menu::side() const {
    if (page_ == Page::keys) return Command::none;
    const Item item = items()[selected_];
    return item >= Item::resolution && item <= Item::overscan ? command_of(item) : Command::none;
}

bool Menu::select_at(int x, int y, bool click) {
    click_step_ = 1;
    if (page_ == Page::keys) {
        if (capturing_ || entry_h_ <= 0 || x < entry_x_ || x >= entry_x_ + entry_w_) return false;
        int now = -1;
        if (y >= rows_y_ && y < rows_y_ + keys_shown_ * entry_h_) now = top_ + (y - rows_y_) / entry_h_;
        else if (y >= footer_y_ && y < footer_y_ + 2 * entry_h_) now = key_rows_ + (y - footer_y_) / entry_h_;
        if (now < 0) return false;
        if (now != selected_) defaults_armed_ = false;
        selected_ = now;
        return true;
    }
    for (const Hit &hit : hits_) {
        if (x < hit.x || x >= hit.x + hit.w || y < hit.y || y >= hit.y + hit.h) continue;
        if (hit.tab >= 0) {  // a tab opens on a click, not when the pointer passes over it
            if (!click) return false;
            next_tab(hit.tab - tab_);
            selected_ = 0;
            click_step_ = 0;
            return true;
        }
        if (hit.item != selected_) quit_armed_ = false;
        selected_ = hit.item;
        click_step_ = hit.step;
        return true;
    }
    return false;
}

void Menu::draw_keys(int window_width, int window_height, const Values &values, Picture &out) {
    static const std::string kTitleText = "Change keys - the game waits", kHint = "Enter / click: change a key     Esc / Circle: back",
                             kFixed = "Not usable: F1 F2 F5 F8 F9 F11 (the program's)", kCapture = "Press a key or mouse button... (Esc: cancel)";
    key_rows_ = static_cast<int>(values.key_rows.size());
    fit();
    const int n = key_rows_, shown = std::min(n, kVisibleRows);
    keys_shown_ = shown;
    const int pad = 8, bar_h = 12, bar_pad = 5, label_chars = 18, keys_chars = 30;
    const int units_w = 2 * pad + 2 * bar_pad + kKeysPageChars * 6;
    const int units_h = pad + 8 + 12 + shown * bar_h + 3 + 2 * bar_h + 11 + 12 + 12 + 8 + pad;
    const int s = std::clamp(std::min(window_height * 4 / 5 / units_h, window_width * 23 / 25 / units_w), 1, 6);
    out.width = units_w * s;
    out.height = units_h * s;
    out.x = std::max(0, (window_width - out.width) / 2);
    out.y = std::max(0, (window_height - out.height) / 2);
    out.rgba.assign(static_cast<std::size_t>(out.width) * out.height, kPanel);
    Canvas c{out};
    const int frame = std::max(1, s / 2);
    c.fill(0, 0, out.width, frame, kFrame);
    c.fill(0, out.height - frame, out.width, frame, kFrame);
    c.fill(0, 0, frame, out.height, kFrame);
    c.fill(out.width - frame, 0, frame, out.height, kFrame);
    const auto fit_text = [](const std::string &t, std::size_t max) { return t.size() <= max ? t : t.substr(0, max - 3) + "..."; };
    const int text_x = (pad + bar_pad) * s, inner_w = out.width - 2 * pad * s;
    int y = pad * s;
    c.text(text_x, y, s, kTitleText, kTitle);
    if (n > shown) {
        const std::string where = std::to_string(top_ + 1) + "-" + std::to_string(top_ + shown) + " of " + std::to_string(n);
        c.text(out.width - text_x - static_cast<int>(where.size()) * 6 * s + s, y, s, where, kDim);
    }
    y += 8 * s + 6 * s;
    c.fill(pad * s, y, inner_w, std::max(1, s / 2), kFrame);
    y += 6 * s;
    entry_x_ = out.x + pad * s;
    entry_w_ = inner_w;
    entry_h_ = bar_h * s;
    rows_y_ = out.y + y;
    const auto line = [&](int index, const std::string &left, const std::string &right) {
        const bool lit = index == selected_;
        if (lit) c.fill(pad * s, y, inner_w, bar_h * s, kBar);
        const std::uint32_t color = lit ? kBarText : kText;
        c.text(text_x, y + 2 * s, s, left, color);
        if (!right.empty()) c.text(text_x + (label_chars + 1) * 6 * s, y + 2 * s, s, fit_text(right, keys_chars), color);
        y += bar_h * s;
    };
    for (int r = 0; r < shown; ++r) {
        const int index = top_ + r;
        const Values::KeyRow &row = values.key_rows[index];
        if (index == selected_ && capturing_) line(index, kCapture, "");
        else line(index, row.label, row.keys);
    }
    y += 3 * s;
    footer_y_ = out.y + y;
    line(n, defaults_armed_ ? "Really put back the default keys?  Enter / Cross again" : "Put back the default keys", "");
    line(n + 1, "Back", "");
    y += 5 * s;
    c.fill(pad * s, y, inner_w, std::max(1, s / 2), kFrame);
    y += 6 * s;
    c.text(text_x, y, s, fit_text(values.key_note, kKeysPageChars), kTitle);
    y += 12 * s;
    c.text(text_x, y, s, kHint, kDim);
    y += 12 * s;
    c.text(text_x, y, s, kFixed, kDim);
}

void Menu::draw(int window_width, int window_height, const Values &values, Picture &out) {
    if (page_ == Page::keys) {
        draw_keys(window_width, window_height, values, out);
        return;
    }
    // everything in font pixels first; one font pixel is `s` window pixels
    const int units_w = 396, units_h = 250;
    const int s = std::clamp(std::min(window_height * 9 / 10 / units_h, window_width * 23 / 25 / units_w), 1, 8);
    out.width = units_w * s;
    out.height = units_h * s;
    out.x = std::max(0, (window_width - out.width) / 2);
    out.y = std::max(0, (window_height - out.height) / 2);
    out.rgba.assign(static_cast<std::size_t>(out.width) * out.height, kPanel);
    Canvas c{out};
    hits_.clear();
    const std::vector<Item> list = items();
    const int line = std::max(1, s / 2);
    const auto box = [&](int x, int y, int w, int h, std::uint32_t fill, std::uint32_t edge, int thick) {
        // rounded: each layer is two crossing rectangles, so the corners keep what was under them
        const auto rounded = [&](int px, int py, int pw, int ph, std::uint32_t color) {
            c.fill(px + s, py, pw - 2 * s, ph, color);
            c.fill(px, py + s, pw, ph - 2 * s, color);
        };
        rounded(x * s, y * s, w * s, h * s, edge);
        rounded(x * s + thick, y * s + thick, w * s - 2 * thick, h * s - 2 * thick, fill);
    };
    const auto words = [&](int x, int y, const std::string &t, std::uint32_t color) { c.text(x * s, y * s, s, t, color); };
    // a button: centred text; the chosen value is red, the highlighted row or button has an orange edge
    const auto button = [&](int x, int y, int w, const std::string &t, bool chosen, bool lit, std::uint32_t color, int item, int tab, int step) {
        box(x, y, w, 15, chosen ? kBar : kButton, lit ? kLit : kFrame, lit ? std::max(2, s) : line);
        words(x + (w - static_cast<int>(t.size()) * 6 + 1) / 2, y + 4, t, color);
        hits_.push_back({out.x + x * s, out.y + y * s, w * s, 15 * s, item, tab, step});
    };

    box(0, 0, units_w, units_h, kPanel, kFrame, std::max(2, s));
    // a second, thin gold line inside the border, and a gem in each corner
    for (const int y0 : {4, units_h - 5}) c.fill(4 * s, y0 * s, (units_w - 8) * s, line, kFrame);
    for (const int x0 : {4, units_w - 5}) c.fill(x0 * s, 4 * s, line, (units_h - 8) * s, kFrame);
    for (const int cx : {5, units_w - 5})
        for (const int cy : {5, units_h - 5})
            for (int d = -3; d <= 3; ++d) {
                const int half = 3 - std::abs(d);
                c.fill((cx - half) * s, (cy + d) * s, (2 * half + 1) * s, s, half > 1 ? kBar : kGold);
            }
    c.text(10 * s + s, 9 * s + s, 3 * s, "Options", kBar);  // shadow
    c.text(10 * s, 9 * s, 3 * s, "Options", kGold);
    // the red rose and the white rose: five round petals and a gold heart, drawn here (27 x 27 font pixels)
    const auto rose = [&](int x0, int y0, std::uint32_t petal, std::uint32_t shade) {
        static constexpr int kPetal[5][2] = {{0, -7}, {7, -2}, {4, 6}, {-4, 6}, {-7, -2}};
        for (int y1 = -13; y1 <= 13; ++y1)
            for (int x1 = -13; x1 <= 13; ++x1) {
                int near = 1000;  // squared distance to the nearest petal's middle
                for (const auto &p : kPetal) near = std::min(near, (x1 - p[0]) * (x1 - p[0]) + (y1 - p[1]) * (y1 - p[1]));
                const int heart = x1 * x1 + y1 * y1;
                if (near > 34 && heart > 30) continue;
                const std::uint32_t color = heart <= 12 ? kGold : heart <= 24 || near > 20 ? shade : petal;
                c.fill((x0 + 13 + x1) * s, (y0 + 13 + y1) * s, s, s, color);
            }
    };
    rose(318, 9, rgba(196, 34, 54, 255), rgba(110, 16, 34, 255));
    rose(352, 9, rgba(240, 236, 226, 255), rgba(168, 160, 164, 255));
    static const char *const kTabs[] = {"Display", "Controls"};
    static const int kTabWidth[] = {60, 66};
    for (int t = 0, x = 10; t < 2; x += kTabWidth[t] + 6, ++t)
        button(x, 37, kTabWidth[t], kTabs[t], t == tab_, t == tab_ && list[selected_] == Item::tabs, t == tab_ ? kLit : kText, 0, t, 0);
    box(10, 55, units_w - 20, 164, kInner, kFrame, line);

    int y = 63;
    const auto index_of = [&](Item item) {
        for (std::size_t i = 0; i < list.size(); ++i)
            if (list[i] == item) return static_cast<int>(i);
        return -1;
    };
    // a row with one button per value
    const auto choice = [&](Item item, const char *name, const std::vector<std::string> &names, int current, int width) {
        const int i = index_of(item);
        const bool lit = i == selected_;
        words(18, y + 4, name, lit ? kLit : kText);
        for (int n = 0; n < static_cast<int>(names.size()); ++n)
            button(120 + n * (width + 6), y, width, names[n], n == current, lit && n == current, kText, i, -1, n - current);
        y += 20;
    };
    if (tab_ == 0) {
        choice(Item::resolution, "Resolution", {"480p", "720p", "1080p", "4K"}, std::clamp(values.scale_next, 1, 4) - 1, 52);
        if (values.widescreen_built) choice(Item::widescreen, "Widescreen", {"16:9 built in"}, 0, 94);
        else choice(Item::widescreen, "Widescreen", {"4:3", "16:9"}, values.widescreen ? 1 : 0, 52);
        {
            const int i = index_of(Item::fullscreen);
            const bool lit = i == selected_;
            words(18, y + 4, "Fullscreen", lit ? kLit : kText);
            box(120, y, 15, 15, kButton, lit ? kLit : kFrame, lit ? std::max(2, s) : line);
            if (values.fullscreen)
                for (int k = 0; k < 9; ++k) c.fill((123 + k) * s, (y + (k < 3 ? 6 + k : 11 - k)) * s, s, 3 * s, kLit);
            hits_.push_back({out.x + 18 * s, out.y + y * s, 118 * s, 15 * s, i, -1, 1});
            y += 20;
        }
        if (renderer_entry_) choice(Item::renderer, "Renderer", {"Classic", "PCSX2"}, values.renderer == "classic" ? 0 : 1, 52);
        if (picture_entries_) {
            // the classic renderer's own settings: click or left and right go through the values
            const auto cycle = [&](Item item, const char *name, const std::string &value) {
                const int i = index_of(item);
                const bool lit = i == selected_;
                words(18, y + 4, name, lit ? kLit : kText);
                button(120, y, 168, value, false, lit, kText, i, -1, 1);
                y += 20;
            };
            static const char *const kSharp[] = {"soft", "sharp", "sharpest"};
            static const char *const kCrop[] = {"off", "3%", "5%", "7%", "10%"};
            cycle(Item::look, "Picture look", values.look);
            cycle(Item::sharp, "Text and menus", kSharp[std::clamp(values.sharp_next, 0, 2)]);
            cycle(Item::overscan, "Overscan crop", kCrop[std::clamp(values.overscan, 0, 4)]);
        }
    } else if (tab_ == 1) {
        // the keys in force, one line per button: the directions on the left, the buttons on the right
        const auto &rows = values.key_rows;
        c.fill(198 * s, 60 * s, line, 134 * s, kFrame);  // the divider between the two columns
        for (int a = 0; a < static_cast<int>(rows.size()) && a < 24; ++a) {
            const int column = a / 12, x = column ? 210 : 18, row_y = 62 + a % 12 * 11;
            words(x, row_y, rows[a].label, kTitle);
            const std::string &keys = rows[a].keys;
            const std::size_t room = column ? 18 : 12;  // the left column ends at the divider
            words(x + (column ? 60 : 108), row_y, keys.size() > room ? keys.substr(0, room - 3) + "..." : keys, kText);
        }
        const int i = index_of(Item::change_keys);
        button(18, 200, 96, "Change keys", false, i == selected_, kText, i, -1, 1);
    }

    if (tab_ == 2) {  // the program is GPL: its notice has to stay reachable from the menu
        for (const char *t : {"Free software, GPL-3.0-or-later, no warranty", "Source: github.com/Justeeno13/dotr-recomp", "Based on: github.com/exoteric33/ps2-native-recomp",
                              "Credits and license: NOTICE.txt and LICENSE"}) {
            words(18, y, t, kText);
            y += 14;
        }
    }

    // level stars: a shaded disc with a five-pointed star, drawn here at the window's own pixels
    const auto level_star = [&](int cx, int cy, bool red) {
        const float r = 6.5f * s, turn = 3.14159265f / 5;
        float px[10], py[10];  // the star's corners, points and hollows in turn, starting at the top
        for (int i = 0; i < 10; ++i) {
            const float reach = (i % 2 ? 0.32f : 0.76f) * r;
            px[i] = reach * std::sin(i * turn);
            py[i] = -reach * std::cos(i * turn);
        }
        const int span = static_cast<int>(r) + 1;
        for (int dy = -span; dy <= span; ++dy)
            for (int dx = -span; dx <= span; ++dx) {
                const float x1 = dx + 0.5f, y1 = dy + 0.5f, far = std::sqrt(x1 * x1 + y1 * y1) / r;
                if (far > 1) continue;
                bool inside = false;
                for (int i = 0, j = 9; i < 10; j = i++)
                    if ((py[i] > y1) != (py[j] > y1) && x1 < (px[j] - px[i]) * (y1 - py[i]) / (py[j] - py[i]) + px[i]) inside = !inside;
                const float light = std::max(0.0f, 1 - std::hypot(x1 / r + 0.3f, y1 / r + 0.4f));  // from the upper left
                const auto shade = [&](int base, int gain) { return std::min(255, base + static_cast<int>(gain * light)); };
                std::uint32_t color = red ? rgba(shade(206, 49), shade(24, 130), shade(16, 40), 255) : rgba(shade(36, 100), shade(28, 90), shade(36, 100), 255);
                if (far > 0.88f) color = red ? rgba(255, 150, 40, 255) : rgba(112, 100, 112, 255);
                if (inside) color = red ? rgba(255, 226, 64, 255) : rgba(236, 220, 128, 255);
                c.fill(cx * s + dx, cy * s + dy, 1, 1, color);
            }
    };
    for (int i = 0; i < 5; ++i) level_star(156 + 16 * i, 20, true);   // beside the title
    for (int i = 0; i < 4; ++i) level_star(375 - 16 * i, 208, false);  // the panel's lower corner

    int x = 10;
    const auto footer = [&](Item item, const std::string &t, int w, std::uint32_t color) {
        const int i = index_of(item);
        button(x, 227, w, t, false, i == selected_, color, i, -1, 1);
        x += w + 6;
    };
    footer(Item::resume, "Resume", 66, kGold);
    footer(Item::save, "Quick save", 78, kText);
    footer(Item::load, "Quick load", 78, kText);
    footer(Item::quit, quit_armed_ ? "Really quit?" : "Quit game", 90, kText);
    footer(Item::about, "About", 40, kText);
}

void Menu::draw_note(int window_width, int window_height, const std::string &text, Picture &out) {
    const int pad = 5;
    const int units_w = 2 * pad + static_cast<int>(text.size()) * 6, units_h = 2 * pad + 8;
    const int s = std::clamp(std::min(window_height / 240, window_width * 9 / 10 / units_w), 1, 6);
    out.width = units_w * s;
    out.height = units_h * s;
    out.x = std::max(0, (window_width - out.width) / 2);
    out.y = std::max(0, window_height / 20);
    out.rgba.assign(static_cast<std::size_t>(out.width) * out.height, kPanel);
    Canvas c{out};
    const int frame = std::max(1, s / 2);
    c.fill(0, 0, out.width, frame, kFrame);
    c.fill(0, out.height - frame, out.width, frame, kFrame);
    c.fill(0, 0, frame, out.height, kFrame);
    c.fill(out.width - frame, 0, frame, out.height, kFrame);
    c.text(pad * s, pad * s, s, text, kTitle);
}

}  // namespace quickmenu
