//
// ============================================================
//  app.cpp  <- 練習・動作確認時にここだけ触る
// ============================================================
//
//  runApp() 内に状態・ロジック・UIを書く。
//  FTXUI はターミナル上で動作するため、ウィンドウ不要。
//

#include "app.h"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>

using namespace ftxui;

void runApp() {
    auto screen = ScreenInteractive::Fullscreen();

    // -- 状態 -----------------------------------------------------------------
    int value = 50;

    // -- コンポーネント -------------------------------------------------------
    auto slider   = Slider("", &value, 0, 100, 1);
    auto btn_dec  = Button(" - ", [&] { if (value > 0)   value--; });
    auto btn_inc  = Button(" + ", [&] { if (value < 100) value++; });
    auto btn_quit = Button("Quit", screen.ExitLoopClosure());

    auto btn_row = Container::Horizontal({btn_dec, btn_inc});
    auto layout  = Container::Vertical({slider, btn_row, btn_quit});

    // -- レンダラー -----------------------------------------------------------
    auto component = Renderer(layout, [&] {
        return vbox({
            text("Value: " + std::to_string(value)),
            separator(),
            slider->Render(),
            hbox({btn_dec->Render(), btn_inc->Render()}),
            separator(),
            btn_quit->Render(),
        }) | border;
    });

    screen.Loop(component);
}
