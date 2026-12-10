# 串

文本编辑器要在一段文字里找到某个词，有时还要把它换成长度不同的新词；编译器则要从源代码里识别关键字和标识符。这些工作既关心字符的先后顺序，也经常把一段连续的字符当成一个整体。本章先讨论**串**怎样表示、怎样编辑，再解决一个贯穿这些操作的问题：在主串中，怎样找到模式串第一次出现的位置？

## 考点速查

本节供复习与自测。初读时可以先跳过，结论的前提和推导都在正文。

| 问题 | 首先检查什么 |
| --- | --- |
| 空串、空格串和结束符是否相同 | 空串长度为零；空格是有效字符；C 字符串的 `\0` 只标记结束，不计入长度 |
| 顺序串的容量是多少 | 容量若指有效字符数，另留一格给 `\0`；若题目给的是数组大小，最多存「数组大小减一」个有效字符 |
| 手算插入或删除 | 插入先给后缀腾地方，删除把后缀往前移；还要处理尾部的结束符 |
| BF 失配后从哪里开始 | 本趟起点为 `i - j`；下一趟从 `i - j + 1` 开始，模式串归零 |
| 手算 `next` | 先看下标从 0 还是从 1 起；本章 `next[0] = -1`，`next[j]` 看的是 `P[j]` **之前**的串 |
| `next` 和前缀函数有何关系 | 对 $j>0$，$\mathrm{next}[j]=\pi[j-1]$；$\pi[j]$ 则包含 `P[j]` |
| 手算 `nextval`、右滑距离和比较次数 | 只跳过必定再次失配的候选；一次失配转移右滑 `j - fail[j]` 格；到 `-1` 后推进主串不算字符比较 |

## 串及其运算

### 主串、子串与位置

把 `commander` 看成线性表，每个元素都是一个字符。查找 `man` 时，三个字符必须挨在一起；明明 `a`、`n`、`r` 都按顺序出现，`anr` 却不在这个串里。串操作关心的不只是字符出现过，还关心它们是不是**连续**出现。

**串**（字符串）是由零个或多个字符组成的有限序列，记为 $S=\text{“}c_1c_2\cdots c_n\text{”}$，其中 $n$ 是串的**长度**。`word = "commander"` 这样的记法中，`word` 是名字，引号内的字符序列才是串值；这里的等号示意绑定关系，不是给 C 字符数组赋值的语句。

由串中一段连续字符组成的串叫作它的**子串**；相对于这段子串，原串叫作**主串**。任意串都是自己的子串。`man` 的首字符在 `commander` 的第 4 个位置，因此首次出现的位序是 4，对应 C 下标 3。子串可以出现不止一次：`ana` 在 `banana` 中的起始位序有 2 和 4，这两次出现还可以重叠。

| 易混淆点 | 例子 | 长度 | 含义 |
| --- | --- | --- | --- |
| **空串** | `""` | 0 | 没有字符；是任意串的子串 |
| **空格串** | `"  "` | 2 | 含一个或多个空格，每个空格都是字符 |
| C 字符串的**结束符** | `\0` | 不计入串长 | 是存储中标记结束的零值字节，不是空格，也不是字符 `0` |

数学位序从 1 起，代码下标从 0 起。长度为 $n$ 的串还有 $n+1$ 个**边界**：首字符之前、相邻字符之间、末字符之后。代码用边界下标 `0` 到 `n` 表示这些位置。空串在每个边界都出现，因为从边界出发取零个字符就是空串；末尾边界因此允许取空子串或查找空模式，却不是一个有效字符下标。这个区分也消除了插入的歧义：「在第 $i$ 个字符之后插入」对应边界下标 `i`，「在第 $i$ 个字符之前插入」对应 `i - 1`。

### C 语言中的字符串

C 字符串以第一个 `\0` 为止。用 `char text[] = "abcd"` 初始化数组时，编译器分配五格，四格装字符，最后一格装 `\0`。`char text[5] = "abcde"` 在 C11 中也是合法的初始化，但只装下五个字母，没有结束符；不能拿这个数组直接调用 `strlen`、`puts` 等需要 C 字符串的函数。

| 易混淆点 | 表达式 | 说明 |
| --- | --- | --- |
| 初始化可写数组 | `char text[] = "abcd"` | 数组里有字面量的副本；可改元素，不能用 `text = "xy"` 给整个数组赋值 |
| 定义只读数组 | `const char text[] = "abcd"` | 同样有一份数组，不可通过它修改元素；`static` 管的是存储期，不等于 `const` |
| 让指针指向字面量 | `const char *text = "abcd"` | 指针可改指向，不复制字面量；修改字符串字面量是未定义行为 |
| 写入指针指向的缓冲区 | `fgets(text, size, stdin)` | `text` 须指向可写且足够大的存储；声明一个未初始化指针不会分配字符空间，错误不一定在编译时被发现 |

对 `char text[8] = "abcd"`，`sizeof text` 是 8 字节，`strlen(text)` 是 4 字节。若手里只有 `char *ptr`（例如数组传给函数后拿到的指针），`sizeof ptr` 得到的是指针本身的大小；它不能告诉函数缓冲区有多大。动态缓冲区则应先检查 `malloc` 的结果，记录分配的容量，用完后 `free`。

本章用 ASCII 例子，把一个 `char` 元素当作一个字符。对 UTF-8 等多字节编码，本章的存储、比较和下标按**字节**工作；`strlen` 不等于人眼所见的字符数，也不会校验字符边界。

### 基本运算与库函数

编辑器给人的操作是取片段、插入、删除和替换；底层还需要复制、连接、求长、比较和定位。例如把 `draft: old` 改成 `draft: new`，先定位 `old`，再把那一段改成 `new`；若改成更长的短语，后缀的存放位置也会随之改变。

| 任务 | C11 标准库中的对应操作 | 容易误用的地方 |
| --- | --- | --- |
| 输出、读一行 | `<stdio.h>` 的 `puts`、`fgets` | `puts` 额外写换行；`fgets` 最多存 `size - 1` 个输入字节，读到的换行会保留，过长一行的剩余部分留待后续读取，读入结果要检查 |
| 读取一个以空白分隔的词 | `<stdio.h>` 的 `scanf`，如 `scanf("%7s", text)`（`text` 至少 8 格） | `%s` 不读取词里的空格；结束本次转换的分隔符通常仍留在输入流里 |
| 复制、连接 | `<string.h>` 的 `strcpy`、`strcat` | 复制的是内容，不会改指针的指向；目标缓冲区须放得下结果及 `\0` 且不能与来源重叠；`strcat` 的目标还须已是 C 字符串 |
| 取一段固定长度的内容 | `<string.h>` 的 `memcpy`（不重叠）或 `memmove`（可重叠） | 它们只搬指定字节数；取完子串后要补 `\0`。`strncpy` 在达到上限时不保证补结束符，来源较短时还会用零填满指定长度 |
| 求长、比较 | `<string.h>` 的 `strlen`、`strcmp` | `strlen` 返回 `size_t`；`strcmp` 只承诺结果的正、零、负，不承诺返回 `1` 或 `-1` |
| 找子串或字符 | `<string.h>` 的 `strstr`、`strchr`、`strrchr` | 找不到返回 `NULL`；否则返回串内的指针。`strstr` 查首次子串，后两者分别查首次、末次字符，包括 `\0` |
| 转小写或大写 | `<ctype.h>` 的 `tolower`、`toupper` | 逐字符处理，输入普通 `char` 时先转为 `unsigned char`；不是 UTF-8 字符串的大小写转换 |

`strcmp` 从头看第一个不同的字节（按 `unsigned char` 的值比较）；若一方是另一方的真前缀，如 `"ab"` 与 `"abc"`，较短者在前。`strchr`、`strrchr` 的第二个参数类型是 `int`；这些定位函数虽然能返回 `char *`，但并不会让原本不可写的对象变成可写的。课件中的 `strcpy_s`、`strncpy_s`、`strcat_s`、`gets_s`、`scanf_s` 不属于所有 C11 实现都必须提供的接口；`strlwr` 和 `strupr` 更不是 C11 标准函数。

## 串的存储结构

### 表示思想

如果要频繁查看第 100 个字符，连续存储只需由起始地址算出下标；若每个字符各有一个链结点，就要沿指针走过去。相反，逐字符链接可以在已知前驱的位置接入或移除结点，不需要把后面的字符全部搬一格。**顺序串**把字符放在连续的存储空间；**链串**把字符放进由指针连接的结点。

![顺序串与两种链串表示](images/strings-storage.svg)

图中三行都是 `hello`。顺序串中的 `\0` 标出有效内容的末尾；链串中的箭头指向下一个结点，不是串的字符。第三行用一个指针串起一整块字符：第一块填满四格，第二块只有 `o` 有效，剩余格不属于串，不应读取为字符。

| 易混淆点 | 顺序串 | 逐字符链串 | 块链串 |
| --- | --- | --- | --- |
| 找下标 `i` 的字符 | 直接访问 `data[i]` | 从头走 `i` 条链接 | 找到第 `i / 4` 块，再取块内下标 `i % 4` |
| 串尾如何确定 | 用长度记录；额外保存 `\0` 可与 C 库配合 | 最后一个结点的后继是 `NULL` | 后继为 `NULL` 标记最后一块，总长度确定最后一块用了几格 |
| 存储的取舍 | 无逐元素指针，本章用固定容量 | 便于逐结点改链，但每个字符都要承担指针和可能的填充开销 | 多个字符分担一个指针，代价是块内处理和末块空位 |

块链串的公式依赖「最后一块之外都填满」这个表示约定。若为了频繁编辑而允许中间块留空，就要另记每个块的有效长度，不能再按 `i / 4` 直接数块。头、尾指针和总长度也只是让部分操作更方便：尾指针可直接找到尾块，却不能直接找到任意中间块，更不能在单向链上直接得到尾块的前驱。

### 表示约定

顺序串 `SeqString` 的 `length` 是有效字符数，取值为 `0` 到 `STRING_CAPACITY`；有效区为 `data[0..length)`，不含 `\0`，而 `data[length]` 恒为 `\0`。这里 `STRING_CAPACITY` 是 255，数组额外留出一格，故数组大小为 256。`SeqString s = {"hello", 5}` 表示一个已有内容的串，`SeqString s = {0}` 表示空串。

逐字符链串不含头结点，也不另存 `\0`；数据结点类型为 `StringNode`，空串用 `NULL` 表示。块链串 `ChunkString` 的 `first` 指向首块，`tail` 指向尾块；空串时二者都是 `NULL`，长度为 0。两种链串的定义只描述布局，不分配结点；后文的链串匹配只借用现存结点，不接管其所有权。

### 代码实现

```c
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#define STRING_CAPACITY 255
#define STRING_CHUNK_CAPACITY 4

typedef struct
{
    char data[STRING_CAPACITY + 1];
    int length;
} SeqString;

typedef struct StringNode
{
    char value;
    struct StringNode *next;
} StringNode;

typedef struct StringChunk
{
    char data[STRING_CHUNK_CAPACITY];
    struct StringChunk *next;
} StringChunk;

typedef struct
{
    StringChunk *first;
    StringChunk *tail;
    int length;
} ChunkString;
```

### 复杂度分析

下标访问在顺序串中是 $\Theta(1)$，在逐字符链串中是 $\Theta(i+1)$，在块链串中是 $\Theta(\lfloor i/4\rfloor+1)$；块大小固定时，后两者的最坏时间都随串长线性增长。求串长若使用已维护的 `length`，只读一个字段，是 $\Theta(1)$；若只有一个以 `\0` 结束的 C 字符串，`strlen` 要扫描到结束符，时间为 $\Theta(n+1)$。逐字符链串未存长度时也需要遍历。

## 顺序串的编辑

### 运算思想

**连接**把两个串的字符首尾拼接；例如 `sun` 和 `rise` 拼成 `sunrise`。不能照搬第一段的结束符并停在那里，否则作为 C 字符串读出来仍只有 `sun`。**取子串**则截出指定的连续一段：从 `sunrise` 的下标 3 起取 4 个字符，就得到 `rise`。

**插入**前先观察后缀要去哪里。在 `abcd` 的边界 2 插入 `XY` 时，`cd` 和结束符从下标 2 起整体右移两格。如果逐字节从左往右搬，第一步就把 `c` 写到了原结束符的位置，最后一步再读原结束符时读到的已经是 `c`。逐字节搬应从右往左；使用 `memmove` 则直接让库处理重叠区间。

| 操作 | 移动或改写 | 结果 |
| --- | --- | --- |
| 在 `abcd` 的边界 2 插入 `XY` | `cd` 与结束符右移两格，腾出的两格写 `XY` | `abXYcd` |
| 从 `abXYcd` 的下标 2 删除两个字符 | `cd` 与结束符左移两格，覆盖 `XY` | `abcd` |
| 从 `abcd` 的下标 1 起，把首次出现的 `bc` 替换成 `ZZZ` | 定位到下标 1；末尾的 `d` 和结束符右移一格 | `aZZZd` |

**删除子串**和**替换**的共同点是：先确定保留的后缀，再把它移到新位置。替换可以一次搬完后缀，不必先删再插、搬两次。为找到要改的位置，示例替换使用下一节的 BF 算法；替换只改首次命中，不是在原串里把每次命中都改掉。

### 接口约定

所有输入串均满足前述表示不变量。调用者提供顺序串对象及结果存储，不分配堆内存。`bool` 操作失败时不改变目标对象。

| 接口 | 位置、边界与结果 |
| --- | --- |
| `string_concat(out, left, right)` | 连接结果超出容量时失败；`out` 可以等于任一输入对象 |
| `string_slice(out, source, start, count)` | 从下标 `start` 起取恰好 `count` 个字符；负数或范围超出时失败。`count == 0` 时允许 `start == length`；`out` 可以就是 `source` |
| `string_insert(target, start, added)` | 在边界 `start` 插入，可以在空串中插入或追加。非法边界或结果超容量时失败；`added` 与 `target` 必须是不同对象 |
| `string_erase(target, start, count)` | 从 `start` 删除最多 `count` 个字符，超过后缀长度则删到末尾；负数或非法边界时失败。删除零个字符是成功的空操作 |
| `string_replace_first(target, start, pattern, replacement)` | 从边界 `start` 起查首次命中，命中才替换；非法边界、未命中或结果超容量时失败。`replacement` 与 `target` 必须是不同对象；空模式在 `start` 处命中，等价于插入 |

例如对 `abcd` 从下标 3 取 2 个字符会失败，但从该处删 2 个字符只会删掉 `d`。这不是同一套越界规则：前者要求取足指定长度，后者按课件的删除规则允许删到末尾。

### 代码实现

连接时先复制右串（包括它的结束符），再复制左串的有效字符。如果 `out` 同时是右串，反过来先写左串会盖掉还没有复制的右串开头；先放右串不会碰到左串需要保留的区间。内部的 `string_splice` 则只负责一个已经验证过的区间，统一插入、删除和替换的搬移。

```c
static int string_find_bf(const SeqString *text, const SeqString *pattern, int start);

static bool string_concat(SeqString *out, const SeqString *left, const SeqString *right)
{
    int left_length = left->length;
    int right_length = right->length;
    if (right_length > STRING_CAPACITY - left_length)
    {
        return false;
    }
    if (out != right || left_length != 0)
    {
        memmove(out->data + left_length, right->data, (size_t)(right_length + 1));
    }
    if (out != left)
    {
        memcpy(out->data, left->data, (size_t)left_length);
    }
    out->length = left_length + right_length;
    return true;
}

static bool string_slice(SeqString *out, const SeqString *source, int start, int count)
{
    if (start < 0 || start > source->length || count < 0 || count > source->length - start)
    {
        return false;
    }
    if (out != source || start != 0)
    {
        memmove(out->data, source->data + start, (size_t)count);
    }
    out->length = count;
    out->data[count] = '\0';
    return true;
}

static void string_splice(SeqString *target, int start, int removed, const char *added,
                          int added_length)
{
    if (added_length != removed)
    {
        int suffix = start + removed;
        memmove(target->data + start + added_length, target->data + suffix,
                (size_t)(target->length - suffix + 1));
        target->length += added_length - removed;
    }
    if (added_length > 0)
    {
        memcpy(target->data + start, added, (size_t)added_length);
    }
}

static bool string_insert(SeqString *target, int start, const SeqString *added)
{
    if (start < 0 || start > target->length || added->length > STRING_CAPACITY - target->length)
    {
        return false;
    }
    string_splice(target, start, 0, added->data, added->length);
    return true;
}

static bool string_erase(SeqString *target, int start, int count)
{
    if (start < 0 || start > target->length || count < 0)
    {
        return false;
    }
    int remaining = target->length - start;
    int removed = count < remaining ? count : remaining;
    string_splice(target, start, removed, NULL, 0);
    return true;
}

static bool string_replace_first(SeqString *target, int start, const SeqString *pattern,
                                 const SeqString *replacement)
{
    int match = string_find_bf(target, pattern, start);
    if (match == -1 || replacement->length > STRING_CAPACITY - (target->length - pattern->length))
    {
        return false;
    }
    string_splice(target, match, pattern->length, replacement->data, replacement->length);
    return true;
}
```

### 复杂度分析

以下把固定容量看作可选的规模上界，按实际串长计字节工作量。连接两个长度分别为 $a$、$b$ 的串写入独立结果，时间为 $\Theta(a+b+1)$；若输出对象就是左串，不必再复制左串。取长度为 $k$ 的子串到独立结果为 $\Theta(k+1)$。这些操作都只用常数个额外变量，输出存储不计入额外空间。

若要插入 $k>0$ 个字符，插入时间为 $\Theta(k+s+1)$，其中 $s$ 是插入点之后的有效字符数；若实际删除非空区间，删除时间为 $\Theta(s+1)$，其中 $s$ 是被删区间之后的有效字符数。两处的 `+1` 都来自结束符。替换先付定位代价，再复制新内容；仅当长度变化时才搬剩余后缀。等长替换不会为了移动结束符而扫描后缀。

## 朴素模式匹配（BF）

### 算法思想

在 `Beijing` 找 `jin` 时，`Beijing` 是**主串**（也称目标串），`jin` 是**模式串**。**模式匹配**是寻找模式串在主串中的出现位置；本章从指定起点开始查找，只返回首次命中。例中首次命中位序为 4，即下标 3。

最直接的办法是枚举对齐位置。**暴力匹配**（Brute Force，BF）在每个候选起点，把模式串从头到尾逐字符比较；一旦遇到不等，当前起点就不可能成功，改试下一个起点。例如在 `abbaba` 中找 `aba`：

| 本趟起点下标 | 本趟比较经过 | 结论 |
| --- | --- | --- |
| 0 | `a = a`，`b = b`，`b ≠ a` | 起点 0 失败，回到主串下标 1 |
| 1 | `b ≠ a` | 起点 1 失败 |
| 2 | `b ≠ a` | 起点 2 失败 |
| 3 | `a = a`，`b = b`，`a = a` | 匹配成功，下标 3（位序 4） |

手算时常用 $i,j$ 分别表示正在比较的主串和模式串下标。前面已匹配 $j$ 个字符，因此本趟起点正是 $i-j$。失配后令 $i\gets i-j+1,\ j\gets0$；若在试题中用的是从 1 起的位序，公式则写成 $i\gets i-j+2,\ j\gets1$。但实现不必真的在两套下标之间来回转换：直接保存本趟起点，写成两层循环，就能读出同一逻辑。若剩余主串长度已经不足，后续也不可能匹配，可以不再试。

逐字符**链串**也能照此进行。此时不能用指针减法找回本趟起点：结点未必相邻。另存一个 `candidate` 指针，失败时让它前进一结点，然后重新从该结点和模式串首结点比较。一直记住究竟哪个是本趟起点，也就不会在失败后把当前比较位置误当作下一趟起点。

### 接口约定

| 接口 | 行为 |
| --- | --- |
| `string_find_bf(text, pattern, start)` | `start` 是允许尝试的最小起点下标，合法范围为 `0..text->length`；返回首次命中的下标，未命中或起点非法返回 `-1`。空模式在任何合法 `start` 处直接命中 |
| `linked_string_find_bf(start, pattern)` | `start` 指向首个允许尝试的数据结点，也可为 `NULL`；`pattern` 指向非空模式的首个数据结点。两条链以 `NULL` 结尾，不含头结点；命中返回借用的起点指针，未命中返回 `NULL` |

### 代码实现

```c
static int string_find_bf(const SeqString *text, const SeqString *pattern, int start)
{
    if (start < 0 || start > text->length)
    {
        return -1;
    }
    int last = text->length - pattern->length;
    for (int candidate = start; candidate <= last; ++candidate)
    {
        int j = 0;
        while (j < pattern->length && text->data[candidate + j] == pattern->data[j])
        {
            ++j;
        }
        if (j == pattern->length)
        {
            return candidate;
        }
    }
    return -1;
}

static const StringNode *linked_string_find_bf(const StringNode *start, const StringNode *pattern)
{
    for (const StringNode *candidate = start; candidate != NULL; candidate = candidate->next)
    {
        const StringNode *text_node = candidate;
        const StringNode *pattern_node = pattern;
        while (text_node != NULL && pattern_node != NULL && text_node->value == pattern_node->value)
        {
            text_node = text_node->next;
            pattern_node = pattern_node->next;
        }
        if (pattern_node == NULL)
        {
            return candidate;
        }
        if (text_node == NULL)
        {
            return NULL;
        }
    }
    return NULL;
}
```

链串实现中，若主串先耗尽且模式还没比完，从更晚起点出发只会有更少的结点，所以可以立刻返回。若两个指针同时变为 `NULL`，须先判断模式串是否耗尽，这时恰好在末尾命中。

### 复杂度分析

设从 `start` 起主串还剩 $n$ 个字符，模式串长 $m>0$。若 $m\le n$，顺序串共有 $n-m+1$ 个候选，最坏时间为 $\Theta((n-m+1)m)$，可用主串全由 `a` 构成、模式为 $m-1$ 个 `a` 后接 `b` 达到；常用较松的上界是 $O(nm)$。若每趟首字符都失配，比较 $n-m+1$ 次，这是**未命中时**的最好情况；若第一趟就成功，需要 $m$ 次比较，这是**命中时**的最好情况。空模式或模式长于剩余主串时不比较字符。

链串版本没有已知长度可用来先排除过长模式，走到链尾才知道剩余结点不足；仍只使用常数个指针，$n,m>0$ 时最多做 $O(nm)$ 次比较。顺序串版本的额外空间也是 $\Theta(1)$。

## KMP：让主串下标不回退

### 算法思想

在 `BBC ABCDAB ABCDABCDABFE` 中找 `ABCDABF`。主串的前四个字符都不能作为起点；从下标 4 开始，前六个字符 `ABCDAB` 全部匹配，随后在主串下标 10 遇到空格，与 `F` 失配。BF 会回到主串下标 5，把已经看过的字符重新比过一遍。可那些位置的值已经知道了，真的还需要重看吗？

把模式串向右试移一格时，模式的 `A` 会对上已知是 `B` 的字符，所以这次对齐肯定失败。再移到主串下标 8，则模式最前面的 `AB` 正对上已经匹配过的最后两个字符 `AB`：这两个字符不必重比，只要继续拿主串下标 10 与模式的 `C` 比。

![KMP 失配前后的两次对齐](images/strings-kmp-shift.svg)

图中上下两次对齐使用同一个主串下标 10。上方模式的 `F` 失配；下方模式的前两格对上已知的 `AB`，因此下一个要比较的是 `C`，不是再从 `A` 开始。**KMP 算法**（Knuth–Morris–Pratt）把这个规律预先算成一张只依赖模式串的表：失配时不回退主串下标，只改模式串的比较位置。

### 真前后缀与 `next`

串的**前缀**从首字符开始，**后缀**到末字符结束；「真」表示不能取整个串。例如 `ABCDAB` 的最长相等真前后缀是 `AB`，长度为 2；`ABCD` 没有非空的相等真前后缀，取空串，长度为 0。

用半开区间 $P[0:j)$ 表示模式串最前面的 $j$ 个字符。比较 `T[i]` 与 `P[j]` 而失配时，已知 $T[i-j:i)=P[0:j)$。假设右移后还保留其中的 $k$ 个匹配字符，那么这 $k$ 个字符一方面是这段已匹配内容的后缀，另一方面必须是新对齐后模式串的前缀。因此可保留的 $k$ 满足

$$
0\le k<j,\qquad P[0:k)=P[j-k:j).
$$

取最大的 $k$，就是只跳过那些已经能排除的起点，并先试**最靠左**的剩余候选。此时滑动 $j-k$ 格；不能为了让单次滑动更远而随便取更小的 $k$，否则可能跳过正确答案。例如在 `aaab` 找 `aab`，下标 2 处失配时，保留前后缀 `a` 才能找到下标 1 的匹配；若直接令 $j=0$，就跳过了它。下次若还在同一主串字符上失配，再继续查表。

本章用从 0 起的 `next`：当 $j>0$ 时，`next[j]` 是 **`P[j]` 之前**那段串的最长相等真前后缀长度，也是失配后新的比较下标；`next[0] = -1` 是**哨兵值**，不是长度，也不是可访问的模式下标。这个值表示本次起点已失败，当前主串字符不用再尝试：令 $i\gets i+1,\ j\gets0$。例如 `ABCDABF` 的 `next` 为 `[-1, 0, 0, 0, 0, 1, 2]`，最后一项看的是 `ABCDAB` 而不是 `ABCDABF`。

下表继续走完长例，`␠` 代表空格。表中的 `(i, j)` 均为下标，区间表示一连串成功的比较。

| 当前状态 | 比较经过 | 接下来的状态 |
| --- | --- | --- |
| `(0, 0)` | `B`、`B`、`C`、`␠` 依次与 `A` 失配，每次经 `-1` 前进 | `(4, 0)` |
| `(4, 0)` | 连续匹配 `ABCDAB` | `(10, 6)` |
| `(10, 6)` | `␠ ≠ F`，保留长度 2 的 `AB` | `(10, 2)` |
| `(10, 2)` | `␠ ≠ C`，`AB` 无非空真前后缀 | `(10, 0)` |
| `(10, 0)` | `␠ ≠ A`，经 `-1` 前进 | `(11, 0)` |
| `(11, 0)` | 连续匹配 `ABCDAB` | `(17, 6)` |
| `(17, 6)` | `C ≠ F`，保留 `AB` | `(17, 2)` |
| `(17, 2)` | 连续匹配剩下的 `CDABF` | `(22, 7)`，返回 `22 - 7 = 15`（位序 16） |

### `next` 与前缀函数的换算

两种表都从模式串本身计算，却不一定记录的是同一段串。读题时先看表的定义，不要只看它叫什么名字。

| 易混淆点 | 所看的串 | 表项的含义 |
| --- | --- | --- |
| 本章的 `next[j]`（下标从 0 起） | `P[0:j)`，**不含** `P[j]` | 失配转移下标；首项是 `-1` |
| **前缀函数** $\pi[j]$（下标从 0 起） | `P[0:j+1)`，**包含** `P[j]` | 最长相等真前后缀长度；首项是 0 |
| 部分试题的 1 位序 `next[r]` | 第 `r` 个字符之前的串 | 转移后的位序；首项是 0，表示无位序可比 |

例如模式 `abab` 的 $\pi$ 是 `[0, 0, 1, 2]`，本章的 `next` 却是 `[-1, 0, 0, 1]`。对 $j>0$ 有 $\mathrm{next}[j]=\pi[j-1]$，而 $\pi[m-1]$ 不会出现在长度为 $m$ 的 `next` 表中：它描述整个模式串，只有完整匹配后仍要继续寻找重叠匹配时才可能用到。若改用第三行的位序约定，把每一项的值加 1，再把下标 `j` 改记作位序 `j + 1`；`abab` 的表因此写成 `[0, 1, 1, 2]`。

### 怎样生成 `next`

若 `next[j]` 已知，记其为 $k$，现在要把 `P[j]` 也纳入已考察的前缀。如果 `P[j]` 与 `P[k]` 相同，原有的真前后缀两边可以同时多接这一个字符，得到 `next[j+1] = k+1`。如果这两个字符不同，长度为 $k$ 的边界接不上，应该再找一个短一些的边界试试，而不是从头枚举所有长度。

较短的相等真前后缀也是当前长度 $k$ 的前缀的真前后缀：因为长度为 $k$ 的前缀与后缀已经相同，取它们对应的首尾短段即可。于是下一个该试的长度是 `next[k]`；仍接不上就沿表继续找。回退到 `-1` 说明就连长度 0 的候选也延长不出长度 1 的边界，此时把下一项写成 0。每次回退只读取已生成的表项。

例如模式 `ababaa` 中，`next[5] = 3`，因为 `ababa` 的最长相等真前后缀是 `aba`。若还要构造后续项（如模式 `ababaaa`），可以这样得到 `next[6]`：

| 已考察前缀长度 $j$ | 候选 $k$ | 查看 `P[j]` 能否接在候选之后 | 下一步 |
| --- | --- | --- | --- |
| 5 | 3 | `P[5] = a`，`P[3] = b` | 回退到 `next[3] = 1` |
| 5 | 1 | `a ≠ P[1] = b` | 回退到 `next[1] = 0` |
| 5 | 0 | `a = P[0] = a` | `next[6] = 1` |

### `nextval`：跳过已知也会失败的比较

普通 `next` 只看已经匹配的片段，回退位置仍有可能马上失配。在主串 `abbabaabc` 中找 `abaabc`，前两个字符相同，到了 `(i, j) = (2, 2)` 时，`b` 与 `a` 失配。普通 `next[2] = 0`，但 `P[0]` 又是 `a`。主串下标仍是 2，`b` 与另一个 `a` 的比较结果并不会改变。

因此构造修正表 **`nextval`** 时，先查看普通表给出的候选 $k=\mathrm{next}[j]$：

- 若 $k=-1$，直接保留 `-1`；不可读取 `P[-1]`。
- 若 `P[k]` 与 `P[j]` 不同，还不能判断它是否能和当前主串字符匹配，应保留 $k$。
- 若二者相同，回退到 $k$ 也一定失配，直接使用已经优化过的 `nextval[k]`。

这里跳过的是**已知不能匹配**的位置，不是把「最长」改成「最短」。每个 $k$ 都小于 $j$，所以可按下标递增原地改表：还没改的当前项提供普通 `next[j]`，更靠左的项已是 `nextval[k]`。模式 `abaabc` 的两张表如下：

| `j` | 0 | 1 | 2 | 3 | 4 | 5 |
| --- | --- | --- | --- | --- | --- | --- |
| `P[j]` | `a` | `b` | `a` | `a` | `b` | `c` |
| `next[j]` | -1 | 0 | 0 | 1 | 1 | 2 |
| `nextval[j]` | -1 | 0 | -1 | 1 | 0 | 2 |

在上述主串中，普通版在 `(2, 2)` 失配后还要比较 `(2, 0)`，再从 `(3, 0)` 连续匹配六次，总计 $3+1+6=10$ 次字符比较。优化版从 `(2, 2)` 直接转到 `-1`，再从 `(3, 0)` 匹配，共 $3+6=9$ 次。由 `-1` 推进不访问模式串，也不算一次字符比较。

### 接口约定

| 接口 | 行为 |
| --- | --- |
| `string_build_next(pattern, failure)` | 调用者为 `failure` 提供至少 `pattern->length` 个 `int`，函数填入本章定义的 `next` 表；空模式不写表 |
| `string_optimize_next(pattern, failure)` | 输入是对应 `pattern` 的普通 `next` 表，就地改成 `nextval`，无需第二张表；空模式不访问表 |
| `string_find_kmp(text, pattern, start, failure)` | 结果、起点和空模式约定同 BF；非空模式使用同一模式生成的 `next` 或 `nextval`。函数只借用表不修改，换主串时可以重用；空模式可传 `NULL` |

### 代码实现

建表时 `j` 同时是当前前缀长度与上一项的下标；`k` 是待检验的相等真前后缀长度，回退时 `j` 不动。搜索时 `j` 换成了当前已匹配长度：只要 `j >= 0`，主串 `i` 之前的这 `j` 个字符与模式串的头 `j` 个字符相同。两处都必须先检查哨兵值，再用 `k` 或 `j` 访问模式串。

```c
static void string_build_next(const SeqString *pattern, int *failure)
{
    if (pattern->length == 0)
    {
        return;
    }
    int j = 0;
    int k = -1;
    failure[0] = -1;
    while (j < pattern->length - 1)
    {
        if (k == -1 || pattern->data[j] == pattern->data[k])
        {
            ++j;
            ++k;
            failure[j] = k;
        }
        else
        {
            k = failure[k];
        }
    }
}

static void string_optimize_next(const SeqString *pattern, int *failure)
{
    for (int j = 1; j < pattern->length; ++j)
    {
        int k = failure[j];
        if (k >= 0 && pattern->data[j] == pattern->data[k])
        {
            failure[j] = failure[k];
        }
    }
}

static int string_find_kmp(const SeqString *text, const SeqString *pattern, int start,
                           const int *failure)
{
    if (start < 0 || start > text->length)
    {
        return -1;
    }
    if (pattern->length > text->length - start)
    {
        return -1;
    }
    int i = start;
    int j = 0;
    while (i < text->length && j < pattern->length)
    {
        if (j == -1 || text->data[i] == pattern->data[j])
        {
            ++i;
            ++j;
        }
        else
        {
            j = failure[j];
        }
    }
    return j == pattern->length ? i - j : -1;
}
```

### 复杂度分析

单看某次失配，KMP 可能沿表连续回退，在同一主串位置做多次比较；「`i` 不回退」并不等于「每个字符只比较一次」。但对整个搜索而言，`j` 只能在 `i` 前进时增大一次，失配时至少减 1，且不会小于 `-1`；若主串还有 $n$ 个字符，`i` 最多前进 $n$ 次，所有 `j` 回退加起来也只有 $O(n)$ 次。因此搜索时间为 $O(n+1)$，而从同一张表进行更大的右滑也不意味着任意主串上必然少做若干次比较。

建表的计数同理：`j` 最多增加 $m-1$ 次，`k` 只在 `j` 增加时加 1，回退时至少减 1，始终不低于 `-1`。建普通表需要 $\Theta(m+1)$ 时间；优化表再做一趟长度为 $m$ 的扫描。计入建表，非空模式在最坏情况下用 $O(n+m)$ 时间；表占 $\Theta(m)$ 额外空间，搜索及原地优化本身只用 $\Theta(1)$ 个额外变量。

## 思考题

### 将四个失配现场化成查表

**题目。** 下表各对串都从下标 0 开始尝试。在首次失配时，写出当前 `(i, j)` 和普通 KMP 下一次实际比较的 `(i, j)`。比较前两例：为什么 $j$ 相同，回退的位置却不同？

| 主串（只列开头） | 模式串 |
| --- | --- |
| `abcabb` | `abb` |
| `aacaab` | `aab` |
| `abcdbbefc` | `abcde` |
| `abadbbefc` | `abafe` |

**思路。** 暂时遮住失配字符，只看已经匹配的片段。第一例与第二例分别留下 `ab`、`aa`；如果右滑一格，`ab` 的尾 `b` 接不上模式的头 `a`，而 `aa` 的尾 `a` 却接得上。故第一例 `(2, 2)` 转到 `(2, 0)`，第二例 `(2, 2)` 转到 `(2, 1)`。第三例的 `abcd` 无非空相等真前后缀，`(4, 4)` 转到 `(4, 0)`；第四例的 `aba` 可保留 `a`，`(3, 3)` 转到 `(3, 1)`。建好表后，每次这样的转移只需常数时间，不依赖已经匹配了多少字符。

### 不要把前缀函数写成 `next`

**题目。** 写出模式 `ababaaababaa` 的普通 `next` 表。若试题用「从 1 起的位序、首项为 0」，结果怎么写？

**思路。** 先观察开头 `ababa` 有长度为 3 的相等真前后缀 `aba`，这项写在下标 5，因为失配的是其后的字符。再把这个字符 `a` 纳入前缀，前后缀长度从 3 回退到 1，再到 0，才接上新的 `a`。沿这个方法填完，得到 `[-1, 0, 0, 1, 2, 3, 1, 1, 2, 3, 4, 5]`。换成位序，每一项加 1，得到 `[0, 1, 1, 2, 3, 4, 2, 2, 3, 4, 5, 6]`（课件选项 B）。按递推生成只需要 $\Theta(m)$ 时间和 $\Theta(m)$ 表空间。

### 数实际的字符比较（2019 年 408）

**题目。** 在主串 `abaabaabcabaabc` 中用普通 KMP 找模式 `abaabc`，首次匹配成功前实际比较了多少对字符？

**思路。** 试着把第一次失配也划在比较次数里：先有五次相等，然后在 `(5, 5)` 比较 `a` 和 `c`，这是第 6 次。回退到 `next[5] = 2` 后，主串下标仍是 5，接下来 `aabc` 四个字符连续匹配。故首次命中下标 3，比较 $6+4=10$ 次（课件选项 A）。这里只数主串字符与模式字符的比较，不计建表；扫描的最坏时间为 $O(n)$。

### 修正表的一次最远右滑（2024 年 408）

**题目。** 用 `nextval` 匹配模式 `aabaab`。主串某个字符与模式某个字符失配时，模式串一次转移最多右滑多少格？

**思路。** 右滑取决于 `j - nextval[j]`，而不只取决于最长的已经匹配片段。写出普通表 `[-1, 0, 1, 0, 1, 2]`，再检查回退后会不会比较同一个字符，得到修正表 `[-1, -1, 1, -1, -1, 1]`。六处的滑动距离依次为 `1, 2, 1, 4, 5, 4`。在 `j = 4` 时失配可以一次右滑 5 格（课件选项 A）：例如主串先匹配完 `aaba`，随后遇到 `c`，继续用 `a` 比一定也失败。枚举这一张表只需 $\Theta(m)$ 时间；这里问的是一次转移，不是把同一个主串字符的多次回退距离相加。
