# gtest_gui サンプル

このリポジトリは、Bazel + GoogleTest で C++ の簡単なテストを実行するサンプルです。

## 構成

- `gtest_gui/srcs/math_utils.cpp`
	- `add(int, int)` の実装
- `gtest_gui/includes/math_utils.hpp`
	- `add(int, int)` の宣言
- `gtest_gui/test/math_utils_test.cpp`
	- GoogleTest 本体
- `gtest_gui/test/args_parser/args_parser.cpp`
	- コマンドライン引数を読む簡易パーサ
- `gtest_gui/test/test_main.cpp`
	- GoogleTest 初期化 + `args_parser` による入力反映

## args_parser の使い方

`args_parser` は `--キー=値` 形式の引数を読み取ります。

利用しているオプション:

- `--a=<int>`
- `--b=<int>`
- `--expected=<int>`
- `--yaml=<string>`

このサンプルでは `a`, `b`, `expected` をテスト入力として利用します。
`yaml` は文字列オプションの読み取り例として実装されています。

## 実行方法

以下は `/workspace` をカレントディレクトリとした例です。

### 1. bazel test で実行（推奨）

`bazel test` でテスト対象へ引数を渡す場合は `--test_arg` を使います。

```bash
bazel test //gtest_gui:math_utils_test \
	--test_arg=--a=7 \
	--test_arg=--b=8 \
	--test_arg=--expected=15
```

### 2. bazel run で実行

`bazel run` では `--` 以降が実行バイナリへ渡されます。

```bash
bazel run //gtest_gui:math_utils_test -- --a=7 --b=8 --expected=15
```

### 3. 生成済みバイナリを直接実行

先にビルドしてから、生成バイナリを直接実行できます。

```bash
bazel build //gtest_gui:math_utils_test
./bazel-bin/gtest_gui/math_utils_test --a=7 --b=8 --expected=15
```

## C++フォーマッター（clang-format）

このリポジトリには `.clang-format` を配置しており、Dockerイメージにも `clang-format` を導入しています。

### Dockerイメージの更新

```bash
docker compose build gtest
```

### フォーマット実行例

```bash
docker compose run --rm gtest clang-format -i \
	gtest_gui/srcs/math_utils.cpp \
	gtest_gui/includes/math_utils.hpp \
	gtest_gui/test/math_utils_test.cpp \
	gtest_gui/test/args_parser/args_parser.cpp \
	gtest_gui/test/args_parser/args_parser.hpp \
	gtest_gui/test/test_main.cpp
```

## 動作イメージ

`add(a, b) == expected` を検証します。
例えば `a=7`, `b=8`, `expected=15` のときテストは成功します。