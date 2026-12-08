# 標準入力から C++ ファイルを受け取り、コメント・空白・改行を削除し、md5 でハッシュする
# (パイプの途中のコンパイラが失敗すると空文字列のハッシュが出てしまうので、出力を一度変数に入れて失敗を検出する)
set -eu
code=$(.competitive-verifier/g++ -dD -E -P -fpreprocessed -)
# (LC_ALL=C: macOS の tr も Linux の tr と同じくバイト単位で空白を消すようにする)
printf '%s' "$code" | LC_ALL=C tr -d '[:space:]' | md5sum | cut -c-6
