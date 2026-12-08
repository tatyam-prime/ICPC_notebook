.PHONY: build check verify serve

VERIFY_DIR = .competitive-verifier/tmp
VERIFY_FILES = $(VERIFY_DIR)/verify_files.json
VERIFY_RESULT = $(VERIFY_DIR)/result.json
VERIFY_PREV_RESULT = $(if $(wildcard $(VERIFY_RESULT)),--prev-result $(VERIFY_RESULT))

CHECK_PDF = python3 build/check_pdf.py notebook.pdf build/notebook.html

# vivliostyle は package.json でバージョンを固定している (npm install で入る)
VIVLIOSTYLE = node_modules/.bin/vivliostyle
# competitive-verifier は pyproject.toml / uv.lock でバージョンを固定している (uv run が入れる)
CV = uv run --locked competitive-verifier

# フォルダの深さによらず、すべてのファイルを対象にする
# (フォルダも前提に含めて、ファイルを削除したときも作り直す)
SRC = $(shell find src)
TEST = $(shell find test)

# pdftotext があれば、PDF から行が欠落していないかも確認する
build: notebook.pdf
	@if command -v pdftotext > /dev/null; then \
		echo "$(CHECK_PDF)"; $(CHECK_PDF); \
	else \
		echo "warning: pdftotext がないため、PDF の欠落チェックを省略します" >&2; \
	fi

check: notebook.pdf
	$(CHECK_PDF)

verify:
	mkdir -p $(VERIFY_DIR)
	clang-format -i $(filter %.test.cpp %.hpp,$(TEST))
	$(CV) oj-resolve --exclude node_modules test/benchmark --config .competitive-verifier/config.toml > $(VERIFY_FILES)
	$(CV) verify --verify-json $(VERIFY_FILES) --check-error --output $(VERIFY_RESULT) $(VERIFY_PREV_RESULT)

URL = "http://127.0.0.1:4000"

serve: build verify
	mkdir -p .competitive-verifier/docs/static
	cp notebook.pdf .competitive-verifier/docs/static/
	cp build/notebook.html .competitive-verifier/docs/static/
	cp build/*.css .competitive-verifier/docs/static/
	$(CV) docs $(VERIFY_RESULT) --verify-json $(VERIFY_FILES) --docs .competitive-verifier/docs --destination .competitive-verifier/_jekyll
	cd .competitive-verifier/_jekyll; \
	bundle install; \
	( sleep 5.5; \
	  ( command -v open && open $(URL) ) || \
	  ( command -v start && start $(URL) ) || \
	  xdg-open $(URL) ) & \
	bundle exec jekyll serve --incremental

notebook.pdf: build/base.css build/notebook.css build/notebook.html
	$(VIVLIOSTYLE) build build/notebook.html -o notebook.pdf

# package-lock.json: 依存 (vivliostyle など) のバージョンを変えたときも作り直す
build/notebook.html: build/build.js build/hash.sh package-lock.json $(SRC) .clang-format
	clang-format -i $(filter %.cpp %.hpp,$(SRC))
	node build/build.js

build/notebook.css: build/build.js
	node build/build.js
