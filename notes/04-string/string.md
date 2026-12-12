<!-- markdownlint-disable MD024 -->

# 数据结构 Chapter 4 · 串

文本编辑器要在一段文字里找到某个词，有时还要把它换成长度不同的新词；编译器则要从源代码里识别关键字和标识符。这些工作既关心字符的先后顺序，也经常把一段连续的字符当成一个整体。本章先讨论 **串** 怎样表示、怎样编辑，再解决一个贯穿这些操作的问题：在主串中，怎样找到模式串第一次出现的位置？

## 串／定义、运算

### 主串、子串、位置

把 `commander` 看成线性表，每个元素都是一个字符——查找 `man` 时，三个字符必须挨在一起；明明 `a`、`n`、`r` 都按顺序出现，`anr` 却不在这个串里。串操作关心的不只是字符出现过，还关心它们是不是 **连续** 出现。

**串**（字符串）是由零个或多个字符组成的有限序列，记为 $S=\text{“}c_1c_2\cdots c_n\text{”}$，其中 $n$ 是串的 **长度**。`word = "commander"` 这样的记法中，`word` 是名字，引号内的字符序列才是串值；这里的等号示意绑定关系，不是给 C 字符数组赋值的语句。

由串中一段连续字符组成的串叫作它的 **子串**；相对于这段子串，原串叫作 **主串**。任意串都是自己的子串。`man` 的首字符在 `commander` 的第 4 个位置，因此首次出现的位序是 4，对应 C 下标 3。子串可以出现不止一次：`ana` 在 `banana` 中的起始位序有 2 和 4，这两次出现还可以重叠。

| 易混淆点 | 例子 | 长度 | 含义 |
| --- | --- | --- | --- |
| **空串** | `""` | 0 | 没有字符；是任意串的子串 |
| **空格串** | `"  "` | 2 | 含一个或多个空格，每个空格都是字符 |
| C 字符串的 **结束符** | `\0` | 不计入串长 | 是存储中标记结束的零值字节，不是空格，也不是字符 `0` |

数学位序从 1 起，代码下标从 0 起。长度为 $n$ 的串还有 $n+1$ 个 **边界**：首字符之前、相邻字符之间、末字符之后。代码用边界下标 `0` 到 `n` 表示这些位置。空串在每个边界都出现，因为从边界出发取零个字符就是空串；末尾边界因此允许取空子串或查找空模式，却不是一个有效字符下标。这个区分也消除了插入的歧义：「在第 $i$ 个字符之后插入」对应边界下标 `i`，「在第 $i$ 个字符之前插入」对应 `i - 1`。

![串 abc 有三个字符、四个边界：字符下标对准格子中央，边界下标对准格子的边线](images/strings-boundaries.svg)

图里上排数的是 **格子**，下排数的是 **缝**。例如，字符下标 `1` 找到的是 `b`；边界下标 `1` 找到的却是 `a` 和 `b` 之间的缝。在那条缝里插入 `X`，就得到 `aXbc`。最右侧的 `3` 是 `c` 后面的边界，它右边没有字符。

### C 语言中的字符串

C 字符串以第一个 `\0` 为止。用 `char text[] = "abcd"` 初始化数组时，编译器分配五格，四格装字符，最后一格装 `\0`。`char text[5] = "abcde"` 在 C11 中也是合法的初始化，但只装下五个字母，没有结束符；不能拿这个数组直接调用 `strlen`、`puts` 等需要 C 字符串的函数。

| 易混淆点 | 表达式 | 说明 |
| --- | --- | --- |
| 初始化可写数组 | `char text[] = "abcd"` | 数组里有字面量的副本；可改元素，不能用 `text = "xy"` 给整个数组赋值 |
| 定义只读数组 | `const char text[] = "abcd"` | 同样有一份数组，不可通过它修改元素；`static` 管的是存储期，不等于 `const` |
| 让指针指向字面量 | `const char *text = "abcd"` | 指针可改指向，不复制字面量；修改字符串字面量是未定义行为 |
| 写入指针指向的缓冲区 | `fgets(text, size, stdin)` | `text` 须指向可写且足够大的存储；声明一个未初始化指针不会分配字符空间，错误不一定在编译时被发现 |

**字面量** 就是把值直接写在源代码里。比如 `int n = 42;` 里的 `42` 是整数字面量，`n` 是变量名；上表里的 `"abcd"` 是 **字符串字面量**，`text` 则是给数组或指针起的名字。双引号是写法的一部分，不存进字符串；这个字面量实际对应 `a`、`b`、`c`、`d` 和末尾的 `\0`。用它初始化 `char text[]` 时，这些字节会复制到一块可写的数组里；用它初始化 `const char *text` 时，只是让指针指向字面量本身，并没有复制字符。

对 `char text[8] = "abcd"`，`sizeof text` 是 8 字节，`strlen(text)` 是 4 字节。若手里只有 `char *ptr`（例如数组传给函数后拿到的指针），`sizeof ptr` 得到的是指针本身的大小；它不能告诉函数缓冲区有多大。动态缓冲区则应先检查 `malloc` 的结果，记录分配的容量，用完后 `free`。

本章用 ASCII 例子，把一个 `char` 元素当作一个字符。对 UTF-8 等多字节编码，本章的存储、比较和下标按 **字节** 工作；`strlen` 不等于人眼所见的字符数，也不会校验字符边界。

### 基本运算、库函数

编辑器给人的操作是取片段、插入、删除和替换；底层还需要复制、连接、求长、比较和定位。例如把 `draft: old` 改成 `draft: new`，先定位 `old`，再把那一段改成 `new`；若改成更长的短语，后缀的存放位置也会随之改变。

下表按头文件列出 C11 接口。`s`、`src` 等输入若要求是 C 字符串，就必须有结束符 `\0`；`dest` 指向调用者准备的可写空间。

> [!TIP]
>
> 原型里的 `restrict` 是对指针用法的约定，不是运行时检查。`restrict` 是程序员给出的承诺：若通过某个 `restrict` 指针修改了一个对象，那么在本次执行过程中，不会再通过其他独立的指针访问该对象。
>
> 拿复制来说，`src` 负责读，`dest` 负责写。若某个字节是通过 `dest` 写的，就不能在同一次调用里又通过独立传入的 `src` 读它。但用 `dest + 1` 访问下一个字节没问题：它还是从 `dest` 算出来的。`restrict` 不是说两个指针永远不能指向同一数组，关键是这次调用实际访问了哪些字节、有没有修改它们。
>
> 例如，`memcpy(text + 1, text, 3)` 要读 `text[0]` 到 `text[2]`，却又要写 `text[1]` 到 `text[3]`。下标 `1` 和 `2` 的字节既从 `src` 读，又通过 `dest` 写，违反了 `memcpy` 不允许重叠的约定。要这样右移三个字符，应使用 `memmove(text + 1, text, 3)`。

| 头文件 | C11 函数原型 | 参数与结果 |
| --- | --- | --- |
| `<stdio.h>` | `int puts(const char *s);` | 把 `s` 输出到标准输出并追加换行。成功返回非负值，失败返回 `EOF`。 |
| `<stdio.h>` | `char *fgets(char *restrict s, int n, FILE *restrict stream);` | 从 `stream` 读入至多 `n - 1` 个字符，读到的换行也保留。成功时补 `\0` 并返回 `s`，在尚未读到字符就遇到文件末尾或读出错时返回 `NULL`。缓冲区须放得下 `n` 个字符；一行没读完，剩余部分留给下次读取。 |
| `<stdio.h>` | `int scanf(const char *restrict format, ...);` | 按 `format` 从标准输入读取。返回成功赋值的项数；若首次转换完成前就遇到输入失败，返回 `EOF`。例如 `scanf("%7s", text)` 跳过开头的空白，最多读入 7 个非空白字符并补 `\0`，`text` 至少要有 8 格；结束本次 `%s` 转换的空白不会被它读走。 |
| `<string.h>` | `char *strcpy(char *restrict dest, const char *restrict src);` | 把 `src` 连同 `\0` 复制到 `dest`，返回 `dest`。目标须放得下整串，来源与目标不得重叠。 |
| `<string.h>` | `char *strcat(char *restrict dest, const char *restrict src);` | 从 `dest` 原来的 `\0` 处开始追加 `src`，并写入新的 `\0`，返回 `dest`。原目标须已经是字符串，缓冲区须放得下拼接结果，两串不得重叠。 |
| `<string.h>` | `void *memcpy(void *restrict dest, const void *restrict src, size_t n);` | 复制 `n` 字节，返回 `dest`；来源与目标不得重叠。 |
| `<string.h>` | `void *memmove(void *dest, const void *src, size_t n);` | 同样复制 `n` 字节并返回 `dest`，但允许来源与目标重叠。 |
| `<string.h>` | `char *strncpy(char *restrict dest, const char *restrict src, size_t n);` | 向 `dest` 写 `n` 个字节并返回 `dest`。若前 `n` 字节内遇到 `\0`，剩余位置补零；否则不补结束符。来源与目标不得重叠。 |
| `<string.h>` | `size_t strlen(const char *s);` | 返回第一个 `\0` 之前的字节数，不计 `\0`，也不返回缓冲区容量。 |
| `<string.h>` | `int strcmp(const char *s1, const char *s2);` | 比较两个字符串，`s1` 较小、相等、较大时分别返回负数、零、正数，不保证恰好返回 `-1` 或 `1`。 |
| `<string.h>` | `char *strstr(const char *s1, const char *s2);` | 返回 `s2` 在 `s1` 中首次出现的位置；找不到返回 `NULL`，`s2` 是空串时返回 `s1` 的起始位置。 |
| `<string.h>` | `char *strchr(const char *s, int c);` | 返回字符 `c` 在 `s` 中首次出现的位置，找不到返回 `NULL`。传入 `'\0'` 可以找到结束符本身。 |
| `<string.h>` | `char *strrchr(const char *s, int c);` | 返回字符 `c` 在 `s` 中最后一次出现的位置，找不到返回 `NULL`；同样可以查找 `'\0'`。 |
| `<ctype.h>` | `int tolower(int c);` | 返回对应的小写字符；没有对应转换时返回 `c`。参数必须是 `EOF` 或可用 `unsigned char` 表示的值。 |
| `<ctype.h>` | `int toupper(int c);` | 返回对应的大写字符；没有对应转换时返回 `c`。参数范围与 `tolower` 相同。 |

`memcpy` 和 `memmove` 只搬指定数量的字节。若取出的是一段不含结束符的子串，要把结果当作 C 字符串使用，就得另外补 `\0`。`strncpy` 也不能保证在写满时补上结束符。

`strcmp` 从第一个不同的字节判定大小，按 `unsigned char` 的值比较；若一方是另一方的真前缀，如 `"ab"` 与 `"abc"`，较短者在前。查找函数返回的指针指向原来的字符串；即使返回类型是 `char *`，也不会让原本不可写的存储变成可写。

把一整段可写的 ASCII 字符串转成小写时，从下标 `0` 走到第一个 `\0`，每轮执行 `text[i] = (char)tolower((unsigned char)text[i]);`。先转为 `unsigned char`，是为了避免把普通 `char` 的负值当作字符传进去。转大写时换用 `toupper`；这种逐字节的做法不适用于 UTF-8 的大小写转换。

## 串的存储结构

### 表示思想

如果要频繁查看第 100 个字符，连续存储只需由起始地址算出下标；若每个字符各有一个链结点，就要沿指针走过去。相反，逐字符链接可以在已知前驱的位置接入或移除结点，不需要把后面的字符全部搬一格。**顺序串** 把字符放在连续的存储空间；**链串** 把字符放进由指针连接的结点。

![顺序串与两种链串表示](images/strings-storage.svg)

图中三行都是 `hello`。顺序串中的 `\0` 标出有效内容的末尾；链串中的箭头指向下一个结点，不是串的字符。第三行用一个指针串起一整块字符：第一块填满四格，第二块只有 `o` 有效，剩余格不属于串，不应读取为字符。

| 易混淆点 | 顺序串 | 逐字符链串 | 块链串 |
| --- | --- | --- | --- |
| 找下标 `i` 的字符 | 直接访问 `data[i]` | 从头走 `i` 条链接 | 找到第 `i / 4` 块，再取块内下标 `i % 4` |
| 串尾如何确定 | 用长度记录；额外保存 `\0` 可与 C 库配合 | 最后一个结点的后继是 `NULL` | 后继为 `NULL` 标记最后一块，总长度确定最后一块用了几格 |
| 存储的取舍 | 无逐元素指针，本章用固定容量 | 便于逐结点改链，但每个字符都要承担指针和可能的填充开销 | 多个字符分担一个指针，代价是块内处理和末块空位 |

块链串的公式依赖「最后一块之外都填满」这个表示约定。若为了频繁编辑而允许中间块留空，就要另记每个块的有效长度，不能再按 `i / 4` 直接数块。头、尾指针和总长度也只是让部分操作更方便：尾指针可直接找到尾块，却不能直接找到任意中间块，更不能在单向链上直接得到尾块的前驱。

> [!NOTE] 表示约定
>
> 顺序串 `SeqString` 的 `length` 是有效字符数，取值为 `0` 到 `STRING_CAPACITY`；有效区为 `data[0..length)`，不含 `\0`，而 `data[length]` 恒为 `\0`。这里 `STRING_CAPACITY` 是 255，数组额外留出一格，故数组大小为 256。`SeqString s = {"hello", 5}` 表示一个已有内容的串，`SeqString s = {0}` 表示空串。
>
> 逐字符链串不含头结点，也不另存 `\0`；数据结点类型为 `StringNode`，空串用 `NULL` 表示。块链串 `ChunkString` 的 `first` 指向首块，`tail` 指向尾块；空串时二者都是 `NULL`，长度为 0。两种链串的定义只描述布局，不分配结点；后文的链串匹配只借用现存结点，不接管其所有权。

### 代码实现

```c
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#define STRING_CAPACITY 255
#define STRING_CHUNK_CAPACITY 4

/* 顺序串 */
typedef struct
{
    char data[STRING_CAPACITY + 1];
    int length;
} SeqString;

/* 逐字符链串 */
typedef struct StringNode
{
    char value;
    struct StringNode *next;
} StringNode;

/* 块链串 */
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

**连接** 把两个串的字符首尾拼接；例如 `sun` 和 `rise` 拼成 `sunrise`。不能照搬第一段的结束符并停在那里，否则作为 C 字符串读出来仍只有 `sun`。**取子串** 则截出指定的连续一段：从 `sunrise` 的下标 3 起取 4 个字符，就得到 `rise`。

**插入** 前先观察后缀要去哪里。在 `abcd` 的边界 2 插入 `XY` 时，`cd` 和结束符从下标 2 起整体右移两格。如果逐字节从左往右搬，第一步就把 `c` 写到了原结束符的位置，最后一步再读原结束符时读到的已经是 `c`。逐字节搬应从右往左；使用 `memmove` 则直接让库处理重叠区间。

| 操作 | 移动或改写 | 结果 |
| --- | --- | --- |
| 在 `abcd` 的边界 2 插入 `XY` | `cd` 与结束符右移两格，腾出的两格写 `XY` | `abXYcd` |
| 从 `abXYcd` 的下标 2 删除两个字符 | `cd` 与结束符左移两格，覆盖 `XY` | `abcd` |
| 从 `abcd` 的下标 1 起，把首次出现的 `bc` 替换成 `ZZZ` | 定位到下标 1；末尾的 `d` 和结束符右移一格 | `aZZZd` |

**删除子串** 和 **替换** 的共同点是：先确定保留的后缀，再把它移到新位置。替换可以一次搬完后缀，不必先删再插、搬两次。为找到要改的位置，示例替换使用下一节的 BF 算法；替换只改首次命中，不是在原串里把每次命中都改掉。

> [!NOTE] 接口约定
>
> 所有输入串均满足前述表示不变量。调用者提供顺序串对象及结果存储，不分配堆内存。`bool` 操作失败时不改变目标对象。
>
> | 接口 | 位置、边界与结果 |
> | --- | --- |
> | `string_concat(out, left, right)` | 连接结果超出容量时失败；`out` 可以等于任一输入对象 |
> | `string_slice(out, source, start, count)` | 从下标 `start` 起取恰好 `count` 个字符；负数或范围超出时失败。`count == 0` 时允许 `start == length`；`out` 可以就是 `source` |
> | `string_insert(target, start, added)` | 在边界 `start` 插入，可以在空串中插入或追加。非法边界或结果超容量时失败；`added` 与 `target` 必须是不同对象 |
> | `string_erase(target, start, count)` | 从 `start` 删除最多 `count` 个字符，超过后缀长度则删到末尾；负数或非法边界时失败。删除零个字符是成功的空操作 |
> | `string_replace_first(target, start, pattern, replacement)` | 从边界 `start` 起查首次命中，命中才替换；非法边界、未命中或结果超容量时失败。`replacement` 与 `target` 必须是不同对象；空模式在 `start` 处命中，等价于插入 |
>
> 例如对 `abcd` 从下标 3 取 2 个字符会失败，但从该处删 2 个字符只会删掉 `d`。这不是同一套越界规则：前者要求取足指定长度，后者按教材的删除规则允许删到末尾。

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

## 朴素模式匹配／BF

### 算法思想

在 `kgrzklyRin` 找 `Rin` 时，`kgrzklyRin` 是 **主串**（也称目标串），`Rin` 是 **模式串**。**模式匹配** 是寻找模式串在主串中的出现位置；本章从指定起点开始查找，只返回首次命中。例中首次命中位序为 8，即下标 7。

最直接的办法是枚举对齐位置。**暴力匹配**（Brute Force，BF）在每个候选起点，把模式串从头到尾逐字符比较；一旦遇到不等，当前起点就不可能成功，改试下一个起点。例如在 `abbaba` 中找 `aba`：

| 本趟起点下标 | 本趟比较经过 | 结论 |
| --- | --- | --- |
| 0 | `a = a`，`b = b`，`b ≠ a` | 起点 0 失败，回到主串下标 1 |
| 1 | `b ≠ a` | 起点 1 失败 |
| 2 | `b ≠ a` | 起点 2 失败 |
| 3 | `a = a`，`b = b`，`a = a` | 匹配成功，下标 3（位序 4） |

手算时常用 $i,j$ 分别表示正在比较的主串和模式串下标。前面已匹配 $j$ 个字符，因此本趟起点正是 $i-j$。失配后令 $i\gets i-j+1,\ j\gets0$；若在试题中用的是从 1 起的位序，公式则写成 $i\gets i-j+2,\ j\gets1$。但实现不必真的在两套下标之间来回转换：直接保存本趟起点，写成两层循环，就能读出同一逻辑。若剩余主串长度已经不足，后续也不可能匹配，可以不再试。

逐字符 **链串** 也能照此进行。此时不能用指针减法找回本趟起点：结点未必相邻。另存一个 `candidate` 指针，失败时让它前进一结点，然后重新从该结点和模式串首结点比较。一直记住究竟哪个是本趟起点，也就不会在失败后把当前比较位置误当作下一趟起点。

> [!NOTE] 接口约定
>
> | 接口 | 行为 |
> | --- | --- |
> | `string_find_bf(text, pattern, start)` | `start` 是允许尝试的最小起点下标，合法范围为 `0..text->length`；返回首次命中的下标，未命中或起点非法返回 `-1`。空模式在任何合法 `start` 处直接命中 |
> | `linked_string_find_bf(start, pattern)` | `start` 指向首个允许尝试的数据结点，也可为 `NULL`；`pattern` 指向非空模式的首个数据结点。两条链以 `NULL` 结尾，不含头结点；命中返回借用的起点指针，未命中返回 `NULL` |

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

设从 `start` 起主串还剩 $n$ 个字符，模式串长 $m>0$。若 $m\le n$，顺序串共有 $n-m+1$ 个候选，最坏时间为 $\Theta((n-m+1)m)$，可用主串全由 `a` 构成、模式为 $m-1$ 个 `a` 后接 `b` 达到；常用较松的上界是 $O(nm)$。若每趟首字符都失配，比较 $n-m+1$ 次，这是 **未命中时** 的最好情况；若第一趟就成功，需要 $m$ 次比较，这是 **命中时** 的最好情况。空模式或模式长于剩余主串时不比较字符。

链串版本没有已知长度可用来先排除过长模式，走到链尾才知道剩余结点不足；仍只使用常数个指针，$n,m>0$ 时最多做 $O(nm)$ 次比较。顺序串版本的额外空间也是 $\Theta(1)$。

## KMP 算法

### 算法思想

BF 的浪费不在于比较得慢，而在于它 **把已经看过的字符又看了一遍**。每次失配后，它把主串下标退回去，从下一个起点重新逐字符比较；可这些字符上一次已经比较过，它们的值是已知的。

在主串 `BBC ABCDAB ABCDABCDABFE` 中找模式 `ABCDABF`。主串下标 0 到 3 的四个字符都不是 `A`，不能作起点；从下标 4 起，`ABCDAB` 六个字符全部匹配；接着主串下标 10 是空格，模式的 `F` 对不上，失配。此时主串下标 4 到 9 的内容 `ABCDAB` 已经确认无误。

BF 的下一步是回到主串下标 5 重来。但既然下标 4 到 9 的字符都已知，就不必真的去读它们，可以直接推演每个候选起点：

| 候选起点 | 模式首字符 `A` 压在哪个已知字符上 | 结论 |
| --- | --- | --- |
| 5 | 下标 5 的 `B` | 必失配，不用比 |
| 6 | 下标 6 的 `C` | 必失配，不用比 |
| 7 | 下标 7 的 `D` | 必失配，不用比 |
| 8 | 下标 8 的 `A`、下标 9 的 `B`，正好是模式的开头 `AB` | 仍然可行 |

下标 5、6、7 都被排除，下标 8 仍然可行，而且它比任何更靠右的可行起点都靠左，所以下一步就试它。模式串右移 4 格后，开头的 `AB` 压在已匹配部分的最后两个字符 `AB` 上；这两个字符的值相同，不必重比，下一步直接拿主串下标 10 的空格与模式下标 2 的 `C` 比较。

![KMP 失配前后的两次对齐](images/strings-kmp-shift.svg)

图中上下两次对齐用的是同一个主串下标 10。上方是失配时的对齐，模式的 `F` 压在空格上；下方是右移 4 格后的对齐，模式的前两格 `AB` 压在已知的 `AB` 上（图中对应的四个格子一并标出），于是下一个要比较的是 `C`，而不是重新从 `A` 比起。**KMP 算法**（Knuth–Morris–Pratt）把这场推演提前做完：失配时主串下标不退回，只改模式串里接下来要比的下标。改到哪里只取决于模式串自己——已匹配那一段的结尾，和模式串的开头，有没有相同的部分。因此这张表只由模式串决定，可以预先算好，匹配时查表即可。

### 真前后缀与 next

刚才那次右移能成立，靠的是「已匹配部分 `ABCDAB` 的结尾 `AB`」与「模式串的开头 `AB`」是同一串字符。给这类结构起个名字。

串的 **前缀** 是从首字符开始的一段，**后缀** 是到末字符结束的一段；「真」表示不取整个串本身。`ABCDAB` 的前缀有 `A`、`AB`、`ABC` 等，后缀有 `B`、`AB`、`DAB` 等；既在开头又在结尾、且不是整个串的，最长的是 `AB`，长度为 2。`ABCD` 开头是 `A`、结尾是 `D`，没有非空的相等真前后缀，长度记为 0。

用半开区间 $P[0:j)$ 表示模式串最前面的 $j$ 个字符（不含 `P[j]`）。比较 `T[i]` 与 `P[j]` 而失配时，已知前面 $j$ 个字符都匹配，即 $T[i-j:i)=P[0:j)$。若右移之后想保留其中 $k$ 个字符不再重比，这 $k$ 个字符要同时满足两件事：它是已匹配那段的结尾 $P[j-k:j)$，也是新对齐下模式串的开头 $P[0:k)$。因此可保留的 $k$ 满足

$$
0\le k<j,\qquad P[0:k)=P[j-k:j).
$$

取最大的 $k$，就是保留得最多的一次右移：既跳过已经能排除的起点，又保证剩下的候选里先试 **最靠左** 的那个。此时模式串共右移 $j-k$ 格。

但 $k$ 不能为了滑得更远而随便取小：少保留一个字符，就可能越过一个还没试过的起点。

用主串 `aaab`（下标 0 到 3）找模式 `aab` 来看。从起点 0 出发，主串下标 0、1 的 `aa` 与模式的前两个字符匹配；到 `(i, j) = (2, 2)` 时，主串的 `a` 对上模式的 `b`，失配。起点 0 已经失败，剩下可试的起点只有 1 和 2。

![aaab 中找 aab：失配时的对齐，以及保留一个字符与不保留字符的两次右移](images/strings-kmp-border.svg)

图中第一行是主串 `aaab`，第二行是失配时的模式串：`aa` 已经匹配，模式的 `b` 对上主串下标 2 的 `a`。第三行是保留 1 个字符的右移：模式开头的 `a` 压在主串下标 1 的 `a` 上，这一个字符不必重比，新起点是 1。第四行是什么都不保留的右移：模式开头的 `a` 压在主串下标 2 的 `a` 上，起点 1 被整个越过，模式的第三个字符 `b` 已经伸到主串末尾之外。

已匹配的 `aa` 的最长相等真前后缀是 `a`，长度 1，KMP 保留这 1 个字符：模式串只右移 1 格，新起点是 1，已匹配部分最后那个 `a`（主串下标 1）直接当作模式的开头。主串下标仍停在 2，模式下标改成 1，接着比下去：

| 步骤 | `(i, j)` | 比较 | 结果 |
| --- | --- | --- | --- |
| 失配时 | `(2, 2)` | `T[2] = a` 与 `P[2] = b` | 不等；保留 1 个字符，转到 `(2, 1)` |
| 1 | `(2, 1)` | `T[2] = a` 与 `P[1] = a` | 相等，前进到 `(3, 2)` |
| 2 | `(3, 2)` | `T[3] = b` 与 `P[2] = b` | 相等，前进到 `(4, 3)`；命中下标 `4 - 3 = 1` |

若为了滑得更远而取 $k=0$，模式串右移 2 格，新起点是 2，起点 1 连试都没试就被越了过去。从 `(2, 0)` 接着比：

| 步骤 | `(i, j)` | 比较 | 结果 |
| --- | --- | --- | --- |
| 1 | `(2, 0)` | `T[2] = a` 与 `P[0] = a` | 相等，前进到 `(3, 1)` |
| 2 | `(3, 1)` | `T[3] = b` 与 `P[1] = a` | 不等；查表得 `next[1] = 0`，转到 `(3, 0)` |
| 3 | `(3, 0)` | `T[3] = b` 与 `P[0] = a` | 不等；`next[0] = -1`，主串下标前进到 4 |
| 结束 | `(4, 0)` | 主串已到末尾 | 返回 `-1`，下标 1 的那次出现被跳过 |

两条路线的差别只在第一步跳了多远：保留 1 个字符，模式串落在起点 1，答案正好在那里；什么都不保留，模式串直接落到起点 2，答案就被越了过去。之后再失配仍是查表回退，主串下标始终没有后退。

本章的 `next` 表用从 0 起的下标。`next[j]` 回答的是：「模式的 `P[j]` 失配时，接下来该用模式的哪个下标去比？」答案就是 `P[j]` **之前** 那段串的最长相等真前后缀长度，它同时也是失配后新的比较下标。`next[0] = -1` 是 **哨兵值**，不是长度，也不是可访问的模式下标：它表示模式首字符就失配了，当前主串字符不可能是任何命中的起点，于是令 $i\gets i+1,\ j\gets0$。

以模式 `ABCDABF` 为例：

| `j` | `P[j]` | `P[j]` 之前的串 | 最长相等真前后缀 | `next[j]` |
| --- | --- | --- | --- | --- |
| 0 | `A` | 空 | 无 | -1 |
| 1 | `B` | `A` | 无，长度 0 | 0 |
| 2 | `C` | `AB` | 无，长度 0 | 0 |
| 3 | `D` | `ABC` | 无，长度 0 | 0 |
| 4 | `A` | `ABCD` | 无，长度 0 | 0 |
| 5 | `B` | `ABCDA` | `A`，长度 1 | 1 |
| 6 | `F` | `ABCDAB` | `AB`，长度 2 | 2 |

即 `next` 为 `[-1, 0, 0, 0, 0, 1, 2]`。最后一项看的是 `ABCDAB` 而不是整个 `ABCDABF`：第 `j` 项只管 `P[j]` 失配时怎么办，整个模式串都匹配完的情形不在表里。

下表用这张表走完开头那个长例。`i` 是主串下标，`j` 是模式下标，`␠` 代表空格；「连续匹配」表示一连串成功的比较。失配时 `i` 不动，只有 `j` 改变。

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

全程 `i` 只前进，从不回退；BF 则要在下标 10 失配后退回下标 5 重来。

### next 与前缀函数

两种表都只从模式串本身计算，但记的串差一个字符。读题时先看表的定义，不要只看它叫什么名字。

| 易混淆点 | 所看的串 | 表项的含义 |
| --- | --- | --- |
| 本章的 `next[j]`（下标从 0 起） | `P[0:j)`，**不含** `P[j]` | 失配转移下标；首项是 `-1` |
| **前缀函数** $\pi[j]$（下标从 0 起） | `P[0:j+1)`，**包含** `P[j]` | 最长相等真前后缀长度；首项是 0 |
| 部分试题的 1 位序 `next[r]` | 第 `r` 个字符之前的串 | 转移后的位序；首项是 0，表示无位序可比 |

以模式 `abab` 为例，把两张表逐项对齐：

| `j` | 0 | 1 | 2 | 3 |
| --- | --- | --- | --- | --- |
| `P[j]` | `a` | `b` | `a` | `b` |
| $\pi[j]$ 看的串（含 `P[j]`） | `a` | `ab` | `aba` | `abab` |
| $\pi[j]$ | 0 | 0 | 1 | 2 |
| `next[j]` 看的串（不含 `P[j]`） | 无 | `a` | `ab` | `aba` |
| `next[j]` | -1 | 0 | 0 | 1 |

`next` 相当于把 $\pi$ 整体右移一格，再在最前面补上 `-1`，所以对 $j>0$ 有 $\mathrm{next}[j]=\pi[j-1]$。$\pi[m-1]$ 描述整个模式串，不会出现在长度为 $m$ 的 `next` 表中；只有完整匹配后仍要继续寻找重叠匹配时才可能用到它。若改用第三行的位序约定，把每一项的值加 1，再把下标 `j` 改记作位序 `j + 1`；`abab` 的表因此写成 `[0, 1, 1, 2]`。

### 怎样生成 next

建表不必对每个前缀重新枚举所有前后缀，而是 **用已经算好的项推出下一项**。

`next[j]` 是一个数：它等于 `P[0:j)` 的最长相等真前后缀的长度。把这个数记作 $k$，于是 `P[0:j)` 里有一段长度为 $k$ 的前缀 `P[0:k)`，还有一段长度为 $k$ 的后缀 `P[j-k:j)`，这两段完全相同。

现在要求 `next[j+1]`，也就是把 `P[j]` 也算进来之后的最长相等真前后缀。最省事的办法是让刚才那对前后缀各多接一个字符：前缀 `P[0:k)` 后面紧跟着的字符是 `P[k]`，后缀 `P[j-k:j)` 后面紧跟着的字符是 `P[j]`。要接得上，这两个字符必须相同，所以要比较的就是 `P[j]` 和 `P[k]`。

![模式 ababaa 在 j = 5、k = 3 时，前缀与后缀各多接一个字符](images/strings-kmp-extend.svg)

图中以模式 `ababaa` 的 `j = 5`、`k = 3` 为例：上排是前缀 `P[0:3)`，下排是后缀 `P[2:5)`，两排都是 `aba`；右端两个格子是各自要接上的那一个字符，上排接 `P[k] = P[3] = b`，下排接 `P[j] = P[5] = a`。这里 `b` 与 `a` 不同，所以长度为 3 的那对前后缀接不上。

- 若 `P[j]` 与 `P[k]` 相同，原有的真前后缀两边可以同时多接这一个字符，长度从 $k$ 变成 $k+1$，得到 `next[j+1] = k+1`。
- 若这两个字符不同，长度为 $k$ 的边界接不上，应该再找一个短一些的边界试试，而不是从头枚举所有长度。

短一些的候选也不必重新找：任何比 $k$ 短的相等真前后缀，同时也是 `P[0:k)` 自己的相等真前后缀，所以其中最长的那个长度就是 `next[k]`。

为什么？设有一个长度 $t<k$ 的候选，它要同时是 `P[0:j)` 的开头 $t$ 个字符和结尾 $t$ 个字符。

- 开头 $t$ 个字符：$t<k$，它们落在前缀 `P[0:k)` 的最前面，就是 `P[0:k)` 的开头 $t$ 个字符。
- 结尾 $t$ 个字符：`P[0:j)` 的最后 $k$ 个字符就是后缀 `P[j-k:j)`，而它与前缀 `P[0:k)` 是同一串；$t<k$，所以这 $t$ 个字符就是 `P[0:k)` 的结尾 $t$ 个字符。

合起来，这个候选既是 `P[0:k)` 的开头 $t$ 个字符，又是它的结尾 $t$ 个字符，也就是 `P[0:k)` 自己的相等真前后缀。反过来，`P[0:k)` 的相等真前后缀也都满足这两条，两边是同一批候选，最长的那个长度正是 `next[k]`。

![ababaa 在 j = 5、k = 3 时，长度 t = 1 的候选落在前后缀的哪一端](images/strings-kmp-shorter.svg)

图中仍是 `ababaa` 的 `j = 5`、`k = 3`，上排前缀与下排后缀都是 `aba`。取 $t=1$：上排取开头 1 个字符 `a`（下标 0），下排取结尾 1 个字符 `a`（下标 4）。因为两排是同一串，这就是 `aba` 的开头 1 个字符与结尾 1 个字符，即 `aba` 自己的相等真前后缀。若取 $t=2$，上排开头是 `ab`，下排结尾是 `ba`，并不相同，所以没有长度 2 的候选。比 3 短的最长候选就是长度 1，也就是 `next[3] = 1`。

若 `next[k]` 这个长度也接不上，就再退到 `next[next[k]]`：理由相同，只是这时要考察的串换成了 `P[0:next[k])`。回退到 `-1` 说明就连长度 0 的候选也延长不出长度 1 的边界，此时把下一项写成 0。每次回退只读取已生成的表项。

模式 `ababaa` 的 `next` 是 `[-1, 0, 0, 1, 2, 3]`；沿这条链给更长的模式 `ababaaa` 求 `next[6]`，`j` 始终是 5，只有候选 `k` 沿表回退：

| 已考察前缀长度 $j$ | 候选 $k$ | 查看 `P[j]` 能否接在候选之后 | 下一步 |
| --- | --- | --- | --- |
| 5 | 3 | `P[5] = a`，`P[3] = b` | 回退到 `next[3] = 1` |
| 5 | 1 | `a ≠ P[1] = b` | 回退到 `next[1] = 0` |
| 5 | 0 | `a = P[0] = a` | `next[6] = 1` |

### nextval／跳过必失败比较

普通 `next` 只看已经匹配的片段，它给出的回退位置仍有可能马上失配，而这次失配的结果其实可以预见。

在主串 `abbabaabc` 中找 `abaabc`，前两个字符相同，到了 `(i, j) = (2, 2)` 时，主串的 `b` 与模式的 `a` 失配。普通 `next[2] = 0`，于是回退到模式下标 0，再拿同一个主串字符 `b` 与 `P[0]` 比一次。但 `P[0]` 也是 `a`：刚才 `b` 比不过 `a`，换一个位置仍然比不过同一个 `a`，这次比较注定失败，可以直接跳过。

因此构造修正表 **`nextval`** 时，先查看普通表给出的候选 $k=\mathrm{next}[j]$：

- 若 $k=-1$，直接保留 `-1`；不可读取 `P[-1]`。
- 若 `P[k]` 与 `P[j]` 不同，回退后要比较的是另一个字符，还不能判断它是否能和当前主串字符匹配，应保留 $k$。
- 若二者相同，回退到 $k$ 后要比较的还是同一个字符，一定失配，直接使用已经优化过的 `nextval[k]`。

这里跳过的是 **已知不能匹配** 的位置，不是把「最长」改成「最短」：表项仍然指向一个可能成功的比较，只是删掉了中间那些必然失败的。每个 $k$ 都小于 $j$，所以可按下标递增原地改表：还没改的当前项提供普通 `next[j]`，更靠左的项已是 `nextval[k]`。模式 `abaabc` 的两张表如下：

| `j` | 0 | 1 | 2 | 3 | 4 | 5 |
| --- | --- | --- | --- | --- | --- | --- |
| `P[j]` | `a` | `b` | `a` | `a` | `b` | `c` |
| `next[j]` | -1 | 0 | 0 | 1 | 1 | 2 |
| `nextval[j]` | -1 | 0 | -1 | 1 | 0 | 2 |

例如 `nextval[2] = -1`：`P[2]` 与 `P[next[2]] = P[0]` 同为 `a`，于是直接取 `nextval[0] = -1`。

在上述主串中，普通版在 `(2, 2)` 失配后还要比较 `(2, 0)`，再从 `(3, 0)` 连续匹配六次，总计 $3+1+6=10$ 次字符比较。优化版从 `(2, 2)` 直接转到 `-1`，再从 `(3, 0)` 匹配，共 $3+6=9$ 次。由 `-1` 推进不访问模式串，也不算一次字符比较。

> [!NOTE] 接口约定
>
> | 接口 | 行为 |
> | --- | --- |
> | `string_build_next(pattern, failure)` | 调用者为 `failure` 提供至少 `pattern->length` 个 `int`，函数填入本章定义的 `next` 表；空模式不写表 |
> | `string_optimize_next(pattern, failure)` | 输入是对应 `pattern` 的普通 `next` 表，就地改成 `nextval`，无需第二张表；空模式不访问表 |
> | `string_find_kmp(text, pattern, start, failure)` | 结果、起点和空模式约定同 BF；非空模式使用同一模式生成的 `next` 或 `nextval`。函数只借用表不修改，换主串时可以重用；空模式可传 `NULL` |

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
