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

// -- ロジック -----------------------------------------------------------------

static std::string run() {
    static std::string output;
    output += "Hello, World!\n";
    return output;
}

// -- アプリ本体（状態・UI・ループを内包） --------------------------------------

void runApp() {
    auto screen = ScreenInteractive::Fullscreen();

    // -- 状態 -----------------------------------------------------------------
    std::string output;

    // -- ボタン ---------------------------------------------------------------
    auto btn_run  = Button("Re-run", [&] { output = run(); });
    auto btn_quit = Button("Quit",   screen.ExitLoopClosure());
    auto buttons  = Container::Horizontal({btn_run, btn_quit});

    // -- レンダラー -----------------------------------------------------------
    auto component = Renderer(buttons, [&] {
        return vbox({
            text(output),
            separator(),
            hbox({
                btn_run->Render(),
                text("  "),
                btn_quit->Render(),
            }),
        }) | border;
    });

    screen.Loop(component);
}
