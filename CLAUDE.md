# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 目的

C++ の練習・動作確認用のGUIベースプロジェクト。2つの独立したサブプロジェクトを持つ。

## ビルド

### Visual Studio から（推奨）
フォルダーを開く → `CppWithGui/` を選択 → CMake が自動構成 → ターゲット選択 → F5

### コマンドライン（各サブディレクトリで実行）
```
cmake -S . -B build
cmake --build build
```

ビルド成果物は `out/` （VS）または `build/` （CLI）に出力される。テストなし。

## アーキテクチャ

### サブプロジェクト構成

| ディレクトリ | project名 | 実行ファイル | GUIの種類 |
|---|---|---|---|
| `glfw_imgui/` | `GlfwImgui` | `GlfwImgui.exe` | ウィンドウ（OpenGL） |
| `ftxui/` | `Ftxui` | `Ftxui.exe` | ターミナルUI |

依存はすべて `FetchContent` で取得。外部インストール不要。

### glfw_imgui の構成

```
glfw_imgui/CMakeLists.txt   FetchContent: glfw(3.4), imgui(v1.91.6)
glfw_imgui/src/
    main.cpp                GLFWウィンドウ生成・ImGuiループ（触らない）
    app.h                   bool drawApp() の宣言（触らない）
    app.cpp                 ← 練習時にここだけ触る
```

`drawApp()` が毎フレーム呼ばれる。`true` を返すとアプリ終了。
ImGuiウィンドウがGLFWウィンドウ全体を占有（タイトルバーなし）。

### ftxui の構成

```
ftxui/CMakeLists.txt        FetchContent: ftxui(v5.0.0)
ftxui/src/
    main.cpp                runApp() を呼ぶだけ（触らない）
    app.h                   void runApp() の宣言（触らない）
    app.cpp                 ← 練習時にここだけ触る
```

`runApp()` 内に状態・ロジック・UIループをすべて書く。
`screen.ExitLoopClosure()` を Quit ボタンに渡して終了。

## ファイル規約

- すべてのソースファイルは **UTF-8 BOM**（EF BB BF）付き
- Write ツールで新規作成するとBOMなしになるため、作成後に以下で変換する:

```python
with open(path, 'r', encoding='utf-8') as f:
    content = f.read()
with open(path, 'w', encoding='utf-8-sig') as f:
    f.write(content)
```

- C++20、MSVC（Windows）環境
