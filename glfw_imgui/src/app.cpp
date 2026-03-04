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

// ── 状態 ──────────────────────────────────────────────────────────────────────

static int g_value = 50;

// ── UI ────────────────────────────────────────────────────────────────────────

bool drawApp() {
    ImGui::Text("Value: %d", g_value);

    ImGui::Spacing();

    ImGui::SliderInt("##slider", &g_value, 0, 100);

    ImGui::Spacing();

    if (ImGui::Button(" - ") && g_value > 0)   g_value--;
    ImGui::SameLine();
    if (ImGui::Button(" + ") && g_value < 100) g_value++;

    ImGui::Spacing();

    if (ImGui::Button("Quit")) return true;

    return false;
}
