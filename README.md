# ICPC_notebook

[![Actions Status](https://github.com/tatyam-prime/ICPC_notebook/workflows/verify/badge.svg)](https://github.com/tatyam-prime/ICPC_notebook/actions) [![GitHub Pages](https://img.shields.io/static/v1?label=GitHub+Pages&message=document+&color=brightgreen&logo=github)](https://tatyam-prime.github.io/ICPC_notebook/)

- CSS 組版で、ファイルを置くだけで PDF が簡単に作れる、ICPC 用ライブラリのすごいテンプレート
- かつ、みんなでつくる最強の ICPC 用ライブラリ (予定)
- [ライブラリのドキュメント](https://tatyam-prime.github.io/ICPC_notebook/)
- [ライブラリをまとめたページ](https://tatyam-prime.github.io/ICPC_notebook/notebook.html)
- [ライブラリをまとめた PDF](https://tatyam-prime.github.io/ICPC_notebook/notebook.pdf)

## private なコピーを作るには

1. 新規 private repository を作る
2. `git clone https://github.com/tatyam-prime/ICPC_notebook.git && cd ICPC_notebook`
3. `git remote set-url origin {your_private_repository_url}`
4. `git commit -m "test" --allow-empty && git push`
5. workflow が動くことを確認
6. [README.md](README.md) をいい感じに修正

## 内容を変更するには

1. [src/\*/\*](src/) の中身を変更する
2. [build/build.js](build/build.js) の設定項目を変更する
3. commit & push

### その他

- [Makefile](Makefile) で clang-format による自動フォーマットを行っています．フォーマットの設定は [.clang-format](.clang-format) で変更できます．
- .md 中の数式 (`$...$` / `$$...$$`) はビルド時に MathJax で SVG に変換されます．中身は TeX としてそのまま解釈されます．

## 手元で動かすには

### 事前にインストールするもの

- node.js・npm
    - `brew install node` / <https://learn.microsoft.com/ja-jp/windows/dev-environment/javascript/nodejs-on-wsl>
- clang-format
    - `brew install clang-format` / `sudo apt install clang-format`
- g++
    - `brew install gcc` / `sudo apt install g++`
- vivliostyle などの依存関係 (バージョンは package.json で固定)
    - `npm install`
- pdftotext: PDF から行が欠落していないか確認する
    - `brew install poppler` / `sudo apt install poppler-utils`
- (手元で verify するなら) uv
    - `brew install uv` / <https://docs.astral.sh/uv/getting-started/installation/>
- (手元でドキュメントページを作るなら) Ruby・Bundler
    - `brew install ruby` / `sudo apt install ruby-bundler`

### PDF を生成する

1. `make build`

### competitive-verifier で verify

1. `make verify`

### competitive-verifier ページを生成

1. `make serve`
