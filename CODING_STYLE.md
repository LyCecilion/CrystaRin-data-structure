# 数据结构笔记：编写约定

## 目录与发布

- `notes/01-overview/`：数据结构概述；`notes/02-linear-list/`：线性表；`notes/03-stack-queue/`：栈和队列；`notes/04-string/`：串；`notes/05-array-list/`：数组和广义表；`notes/06-tree/`：树和二叉树；`notes/07-graph/`：图；`notes/08-search/`：查找；`notes/09-sort/`：排序。每章独立成文，目录编号与课程章节一致。
- 正文用中文题名；配图放在同章 `images/` 下，用相对路径引用。发布时复制整章，不需要复制测试或仓库配置。
- 章节插图以 `figures/parts/` 下的 TikZ 源稿为准，共用 `figures/preamble.tex` 的样式，并在 `figures/parts-order.txt` 注册。修改源稿后运行 `sh figures/export.sh`，用 pdfLaTeX 和 `pdftocairo` 重新导出 SVG。
- `tests/` 保存验证程序。在仓库根目录执行 `python3 tests/check.py`，直接检查文章中的 C 代码和本地图片。
- `problems/` 保存上机题。每组题用 `lab.md` 说明题意、输入输出和样例，每道题提供可单独编译的 C11 程序。样例输入与输出使用成对的 `text` 代码块，块前分别标注 `**样例输入**` 和 `**样例输出**`；运行 `python3 tests/check_problems.py` 核对。题图同样使用 TikZ 源稿，导出到各组题目的 `images/`。
- `homework/` 保存作业题、答案和题图。题图使用同一套 TikZ 样式，导出至各套题的 `images/`，题目页用相对路径引用。原图保存在同套题的 `images-original/`，与重绘版同名，仅扩展名不同。只重绘一部分时，可把不含 `.tex` 的源稿名传给 `sh figures/export.sh`，仅导出指定题图。

## 术语与接口

数学位序从 1 起，代码下标从 0 起。`length` 是元素个数，`capacity` 是最多可容纳的元素数；`sentinel` 是不存放有效载荷的头结点，`first` 是首个数据结点，`tail` 是尾结点。结点和结点中的值不是同一概念。

使用 C11、4 空格、`Type *ptr`、`NULL`、`<stdbool.h>` 的 `bool`。类型用 `CamelCase`，函数和变量用 `lower_case`，宏和枚举常量用 `UPPER_CASE`。优先按职责命名；短循环中的 `i` 无须展开。格式与静态检查沿用根目录的 `.clang-format` 和 `.clang-tidy`。

长度和下标用 `int`，前提是规模可由 `int` 表示。按值查找下标返回首次匹配的下标，未命中返回 `-1`；查找结点可返回借用指针，未命中返回 `NULL`。创建堆对象成功后交付所有权，失败返回 `NULL`；若由调用者提供存储，不必引入堆分配。用 `malloc` / `free` 管理堆结点。

有可报告失败的操作返回 `bool`，说明失败时对象及输出参数的状态；谓词的 `false` 表示性质不成立，不是错误。无须报告结果的操作返回 `void`。用 `const` 标出只读访问。不在数据结构操作里读键盘、打印错误或约定某个元素值为输入结束标志。

## 讲解与验证

先说明问题、表示及不变量，再解释操作为何正确。给出影响调用的前置条件、边界、结果及所有权；复杂度要说明是否计入定位、扩容或输出。注释解释意图，不翻译语句。算法可以用文字描述；标为 `c` 的围栏则是实际 C11 代码，同章按阅读顺序拼接即可编译。
