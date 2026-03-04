//
// ============================================================
//  app.cpp  ← 練習・動作確認時にここだけ触る
// ============================================================
//
//  drawApp() が毎フレーム呼ばれる。
//  ・ImGui::* でUI部品を置く
//  ・true を返すとアプリ終了
//

#include "app.h"
#include <imgui.h>
#include <string>

// ── 状態 ──────────────────────────────────────────────────────────────────────

static std::string g_output;

// ── ロジック ──────────────────────────────────────────────────────────────────

static void run() {
    g_output += "Hello, World!\n";
}

// ── UI ────────────────────────────────────────────────────────────────────────

bool drawApp() {
    // 出力表示
    ImGui::TextUnformatted(g_output.c_str());

    ImGui::Spacing();

    // Re-run ボタン
    if (ImGui::Button("Re-run")) {
        run();
    }

    ImGui::SameLine();

    // 終了ボタン（true を返すと main.cpp がウィンドウを閉じる）
    if (ImGui::Button("Quit")) {
        return true;
    }

    return false;
}
