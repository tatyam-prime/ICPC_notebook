const title = "ICPC Notebook";  // タイトル (先頭に表示)
const teamname = "tatyam/ICPC_notebook";   // チーム名 + 大学名 (各ページ左上に表示)
const fontsize = "7.4pt";       // フォントサイズ
const orientation = "portrait";     // portrait (縦長) / landscape (横長)
const num_columns = 2;          // 何段組みか
const break_after_toc = "column"; // toc の後に : page (改ページする) / column (改段する) / auto (強制しない)
const section_order = ["template", "data-structure", "math", "modint", "FPS", "graph", "graph/tree", "flow", "string", "algorithm", "geometry", "memo"];   // src/* のフォルダを読み出す順序



const fs = require('fs');
const html_escape = require('escape-html');
const prism = require('prismjs');
const loadLanguages = require('prismjs/components/');
loadLanguages("c");
loadLanguages("cpp");
loadLanguages("python");
loadLanguages("sh");
const cp = require('child_process');
const marked = require('marked');
const MathJax = require('@mathjax/src');

// .md 中の数式 ($...$ / $$...$$) は、ビルド時に MathJax で SVG に変換して埋め込む
// (ブラウザ上で後から数式を描画すると、vivliostyle が改ページ位置を決めた後に
//  数式の大きさが変わり、段の末尾の行が押し出されて PDF から消える: #3)
const mathErrors = [];  // 数式のエラー (ファイルごとにまとめて報告する)
marked.use({
    async: true,
    extensions: [{
        name: "math",
        level: "inline",
        start: (src) => src.indexOf("$"),
        tokenizer(src) {
            const match = /^\$\$([^$]+?)\$\$|^\$([^$\n]+?)\$/.exec(src);
            if (match) {
                return { type: "math", raw: match[0], tex: (match[1] ?? match[2]).trim(), display: match[1] !== undefined };
            }
        },
        renderer: (token) => token.html,
    }],
    async walkTokens(token) {
        if (token.type === "math") {
            try {
                const node = await MathJax.tex2svgPromise(token.tex, { display: token.display });
                token.html = MathJax.startup.adaptor.outerHTML(node);
            } catch (e) {
                mathErrors.push(`${token.raw}: ${e.message}`);
                token.html = "";
            }
        }
    },
});

let codeContent = "";
let ToCContent = "";

// ファイルを開いて中身を取り出し、拡張子によって prism.js でパース & HTML エンコードを行う
async function addCode(section, filename) {
    const path = `src/${section}/${filename}`;
    const bytes = fs.readFileSync(path);
    let text = bytes.toString();

    // タイトル行 (別のフォルダに同じ名前のファイルがあっても id がぶつからないよう、id はフォルダ込みにする)
    // (href は URL なので、% などを含むファイル名でも壊れないようにエンコードする)
    const id = `${section}/${filename}`;
    const name = html_escape(filename);
    ToCContent += `
    <li><a href="#${html_escape(encodeURIComponent(id))}">${name}</a></li>`;
    codeContent += `
    <div class="filename">
        <h2 id="${html_escape(id)}">${name}</h2>`;

    // C++ ならハッシュ値を計算 (hash.sh が失敗したら、間違ったハッシュを載せずにビルドを止める)
    // (ハッシュは、コンテストで sh hash.sh に貼るのと同じく、ファイルのバイト列そのものから計算する)
    if (filename.endsWith(".cpp") || filename.endsWith(".hpp")) {
        const text_hash = cp.execSync("sh build/hash.sh", { input: bytes }).toString().trim();
        if (!/^[0-9a-f]{6}$/.test(text_hash)) {
            throw new Error(`${path}: md5 を計算できません (build/hash.sh の出力: ${JSON.stringify(text_hash)})`);
        }
        codeContent += `
        md5: ${text_hash}`;
    }
    codeContent += `
    </div>`;

    const highlight_text = await (async function () {
        // .md ファイルは marked で HTML にコンパイル
        if (filename.endsWith(".md")) {
            const html = await marked.parse(text, { gfm: true });
            if (mathErrors.length) {
                throw new Error(`${path}:\n  ${mathErrors.splice(0).join("\n  ")}`);
            }
            return html;
        }
        // 空行に空白を入れる
        text = text.replace(/\n\n/g, "\n \n");
        text = text.replace(/\n\n/g, "\n \n");
        // prism.js でパース & HTML エンコード
        if (filename.endsWith(".cpp") || filename.endsWith(".hpp")) {
            return prism.highlight(text, prism.languages.cpp, "cpp");
        }
        if (filename.endsWith(".py")) {
            return prism.highlight(text, prism.languages.python, "python");
        }
        if (filename.endsWith(".sh")) {
            return prism.highlight(text, prism.languages.sh, "sh");
        }
        return html_escape(text);
    })();

    codeContent += `
    <div class="content content-${filename.split('.').pop()}">`;
    if (filename.endsWith(".md")) {
        codeContent += highlight_text;
    } else {
        codeContent += `
    <pre><code>${highlight_text}</code></pre>
`;
    }

    codeContent += '</div>\n';
}

async function main() {
    await MathJax.init({
        loader: { load: ["input/tex", "output/svg"] },
        tex: { formatError: (jax, err) => { throw err; } },  // 数式の書き間違いはビルドエラーにする
        svg: { fontCache: "none" },  // SVG 内で id 参照 (<use>) を使わない
    });

    for (const section of section_order) {
        ToCContent += `
    <li><a class="section" href="#${section}">${section}</a></li>
    <ol>`;
        codeContent += `
    <h2 class="section" id="${section}">${section}</h2>
`;

        const folder = "src/" + section;

        if (fs.existsSync(folder)) {
            // フォルダ内のファイルを読み込む
            for (const file of fs.readdirSync(folder)) {
                if (fs.statSync(folder + "/" + file).isFile()) {
                    await addCode(section, file);
                }
            }
        } else {
            // フォルダが空だったら warning を出す
            console.warn(`Warning: ${folder} does not exist.`);
        }

        ToCContent += `
    </ol>`;
    }

    // build/notebook.html を出力
    fs.writeFileSync("build/notebook.html", `<!DOCTYPE html>
<!-- generated by build/build.js -->
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>${title}</title>
    <!-- MathJax (数式は build/build.js で SVG に変換済み) -->
    <style>${MathJax.startup.adaptor.textContent(MathJax.svgStylesheet())}</style>
    <!-- css -->
    <link rel="stylesheet" type="text/css" href="notebook.css" />
</head>
<body>
    <h1 id="title">${title}</h1>
    <!-- 目次 -->
    <nav id="toc" role="doc-toc">
        <ol>
            ${ToCContent}
        </ol>
    </nav>

    ${codeContent}
</body>
</html>`);

    // build/notebook.css を出力
    fs.writeFileSync("build/notebook.css", `/* generated by build/build.js */
@import url("base.css");

html,
code {
    font-size: ${fontsize};
}

nav#toc {
    break-after: ${break_after_toc};
}

@media print {
    body {
        column-count: ${num_columns};
    }

    @page {
        size: A4 ${orientation};

        /* ヘッダー */
        @top-left {
            content: "${teamname}";
        }
    }
}`);

    // .competitive-verifier/docs/_config.yml を出力
    // (exclude: ドキュメントページに載せないファイル。build/ は PDF を作るためのスクリプト)
    fs.writeFileSync(".competitive-verifier/docs/_config.yml", `
# generated by build/build.js
title: '${title}'
exclude: ['node_modules', 'test/benchmark', 'build']
`);
}

main().catch((e) => {
    console.error(e.message);
    process.exit(1);
});
