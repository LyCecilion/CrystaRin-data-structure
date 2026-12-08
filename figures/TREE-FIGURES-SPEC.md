# 画图规范（树和二叉树章）

## 工作方式

你负责 `figures/parts/` 下若干 `.tex` 文件。每个文件**恰好一个** `tikzpicture`，产出笔记的一幅插图。

每个 parts 文件的格式（第一行 `%out` 标记必不可少，它决定导出位置）：

```tex
%out 06-tree/<图片名>
\begin{tikzpicture}
...
\end{tikzpicture}
```

**绝对不要**写 `\documentclass`、`\usetikzlibrary`、`\tikzset`、`\begin{document}`——这些都由共享导言 `figures/preamble.tex` 提供。导言里已经定义好的样式：

- `box`：矩形结点（ink 边框、淡蓝填充、最小 9mm×7mm）
- `selected node`：强调结点（teal 边框、teal 填充）
- `arr`：ink 色带箭头连线（Stealth 箭头）
- `note`：小号灰蓝注解文字
- 颜色：`ink`、`muted`、`accent`；也可用 `teal!12`、`blue!4` 等标准混合色

**你的专属样式**：在每个文件里、`\begin{tikzpicture}` 之后用 `\tikzset` 局部定义即可（各文件互不影响）。树结点统一约定为圆形：

```tex
\tikzset{tnode/.style={circle,draw=ink,fill=blue!4,minimum size=7mm,inner sep=0.5mm},
         tsel/.style={tnode,draw=accent,fill=teal!12},
         tedge/.style={draw=ink}}
```

**验证**：写完每个文件后，必须自己试编译确认无误：

```sh
cd figures && work=$(mktemp -d)
{ cat preamble.tex; echo '\begin{document}'; cat parts/你的文件.tex; echo '\end{document}'; } > "$work/t.tex"
pdflatex -halt-on-error -interaction=nonstopmode -output-directory="$work" "$work/t.tex"
```

报错就修到通过为止。**不要**运行 `export.sh`、**不要**改动 `preamble.tex`、`parts-order.txt` 或其他人的 parts 文件。

## 通用绘图约定

- 树结点：圆形 `tnode`，内写大写字母；连线用无箭头的 `tedge`（parent--child 用 straight lines），表示指针/线索时才用带箭头的 `arr`。
- 树的层次布局：根在 y=0，每向下一层 y 减 1.4cm 左右；叶子层结点水平间距 ≥1.2cm，避免重叠。
- 注解文字用 `note` 样式，放在图旁或图下，中文可用（导言默认字体不支持中文！**一律用英文或数学记号作图内标注**，如 `front`、`rear`、`root`、`left`、`right`、`depth`、`parent`）。
- 虚结点用 `@` 字符、圆形虚线边框：`circle,draw=ink,dashed,fill=white,minimum size=7mm`。
- 数组用一排 `box`（最小宽度 1cm），下标用 `note` 标在格子上方。

## 两棵标准树（多幅图共用，坐标必须一致）

**标准树 T8**（用于 dfs-orders、bfs-levelorder、reconstruct、inthread、seq-general）：

```
        A
       / \
      B   E
       \   \
        C   F
       /   /
      D   G
         / \
        H   K
```

结构定义：A 的左孩子 B、右孩子 E；B 只有右孩子 C；C 只有左孩子 D；E 只有右孩子 F；F 只有左孩子 G；G 的左孩子 H、右孩子 K。
这棵树的**先序遍历恰好是字母序** ABCDEFGHK，中序 BDCAEHGKF，后序 DCBHKGFEA，层序 ABECFDGHK（第1层 A；第2层 B,E；第3层 C,F；第4层 D,G；第5层 H,K）。

建议坐标（x 单位 cm，可微调避免重叠，但相对结构不变）：
A(0,0) B(-2.2,-1.4) E(2.2,-1.4) C(-1.4,-2.8) F(3.0,-2.8) D(-2.2,-4.2) G(2.2,-4.2) H(1.5,-5.6) K(3.1,-5.6)

**标准树 T5**（用于 reconstruct 的递归划分讲解）：根 A；A 左 B 右 C；B 只有右孩子 D；C 只有左孩子 E。
先序 = A B D C E，中序 = B D A E C，后序 = D B E C A。

## 通用树（用于术语、表示法、存储、转换）

**通用树 G8**：A 的孩子（从左到右）B、C、D；B 的孩子 E、F；C 无孩子；D 的孩子 G；G 的孩子 H。
