# 栈和队列

依次放入 `4、7、9`，下一次取出哪个数？如果是在撤销编辑，应该先撤销最近的 `9`；如果是按到达顺序处理请求，就应该先处理最早的 `4`。两者存的都是一个线性序列，区别只在于**允许从哪一端取**。本章先讲只在同一端存取的栈，再讲在一端进入、另一端离开的队列。

栈的应用场景有很多：

- **嵌套函数调用**。若 `main` 调用 `parse`，`parse` 又调用 `read`，则正常返回时要先回到 `parse`，再回到 `main`。调用栈适合保存这些尚未完成的调用。它描述的是恢复顺序，并不意味着每个参数都必须压栈：具体实现也会使用寄存器。
- **中断现场恢复**。若处理一个中断时又进入另一个中断，则通常先恢复内层打断的现场，再恢复外层打断的现场。具体保存哪些寄存器、由硬件还是软件保存，取决于平台，并没有一份所有中断都要压栈的寄存器清单。
- **表达式计算与进制转换**。表达式中运算符的先后取决于优先级比较，进制转换中余数的输出顺序与产生顺序相反，两者都靠栈组织数据。这两类应用将在后文专门展开。

## 考点速查

本节供复习与自测：初读时可以先跳过，学完全章后再回来核对。表中每一格的依据都在后文对应小节。

### 各实现的操作代价

| 操作 | 顺序栈 | 链栈（带头结点） | 共享栈 | 循环队列（留一格） | 链队列 |
| --- | --- | --- | --- | --- | --- |
| 进栈／入队 | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ |
| 出栈／出队 | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ |
| 取栈顶／队头 | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ |
| 判空 | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ |
| 求长度 | $O(1)$，即 `top + 1` | $\Theta(n)$ | $O(1)$ | $O(1)$，按公式算 | $\Theta(n)$ |
| 容量 | 编译期固定 | 按需分配 | 两栈共用一块 | 固定，牺牲一格 | 按需分配 |
| 主要代价 | 容量固定，会上溢 | 每结点多一个链接，分配可能失败 | 一侧暴涨会让另一侧提前失败 | 少用一个槽位 | 每结点多一个链接，分配可能失败 |

### 十条结论

1. 栈只允许在一端插入和删除（LIFO），队列只允许一端插入、另一端删除（FIFO）；两者都是**运算受限的线性表**，存储方式与次序规则无关。
2. 顺序栈用 `top` 记录栈顶下标：空栈 `top = -1`，元素个数 `top + 1`，因此不必另存长度，也不会出现「长度与栈顶对不上」。
3. 上溢是「栈满仍进栈」，下溢是「空栈仍出栈」。链栈没有上溢，但分配可能失败；下溢在两种实现里都存在。
4. 共享栈的两个栈底固定在数组两端、栈顶向中间生长；**满栈条件不分侧**：`left_top + 1 == right_top`，此时两栈元素总数恰好等于容量。
5. 链栈把栈顶放在表头：进栈改表头链接、出栈摘表头，都不必遍历。缓存尾指针也没有用——删除尾结点仍要先找它的前驱。
6. 顺序队列的下标只向右走，会出现**假上溢**：数组还有空位，`rear` 却已走到尽头。三种解法是搬移（每次 $O(n)$）、循环队列、链队列。
7. 循环队列在 `front == rear` 时无法区分空与满，必须补充信息：留一格（可用 `C - 1` 格）、`tag` 标志（可用 `C` 格）、长度法（可用 `C` 格）。**判断式属于具体表示，不是「循环队列」这四个字自带的公式。**
8. 留一格法牺牲的那一格并不固定在某个下标上，而是队头在环上的前一格；长度法用 `(front + length) % C` 推出下一写入位置，可以省掉 `rear`。
9. 链队列必须同时有头指针和尾指针，入队才能是 $O(1)$；**删至空时必须把 `rear` 复位到头结点**，否则下次入队会写已释放内存。
10. 双端队列两端都可插入和删除。输入受限＝只有一个入口、两端都能出；输出受限＝只有一个出口、两端都能进。栈的经典应用是表达式求值、括号匹配、进制转换与递归；队列的经典应用是层次遍历与广度优先搜索。

**补充结论。** $n$ 个互异元素按固定顺序进栈，可能的出栈序列共有 $\frac{1}{n+1}\binom{2n}{n}$ 个（卡特兰数）。$n=3$ 时是 $5$ 个而不是 $3!=6$ 个——`3, 1, 2` 就不可能出现。

## 栈：后进先出的线性表

**栈是只能在表的一端（栈顶）进行插入和删除运算的线性表，即运算受限的线性结构。** 允许操作的一端称为**栈顶**，栈顶元素的位置由**栈顶指针**给出；不允许操作的一端称为**栈底**。

栈遵循 **LIFO**（Last In First Out，后进先出）的规则：后入栈的元素先于先入栈的元素出栈。以依次进栈 `4, 7, 9` 为例：

| 操作 | 栈内元素（栈底在左） | 说明 |
| --- | --- | --- |
| 初始 | 空 | |
| `push(4)` | `4` | `4` 是栈底 |
| `push(7)` | `4, 7` | `7` 成为栈顶 |
| `push(9)` | `4, 7, 9` | `9` 成为栈顶 |
| `pop` 得 `9` | `4, 7` | 最后进栈的最先出栈 |
| `pop` 得 `7` | `4` | |

后进先出并不是可以违反的规则，而是栈的全部行为：无论实现用什么存储方式，使用者只能按上表的次序观察到元素。

栈的基本操作有：初始化、判空、求元素个数、进栈（`push`）、出栈（`pop`）、取栈顶元素（`peek`）。栈可以使用顺序存储或链式存储，下面分别考察。

## 顺序栈

对于顺序栈，需要利用一组地址连续的存储单元依次存放自栈底到栈顶的数据元素，一般用一维数组表示；同时附设一个栈顶指针，动态指示栈顶元素在数组中的下标。

### 算法思想：以栈顶下标维护有效区间

顺序栈的有效元素占据数组开头的连续区间，`top` 记录栈顶元素的下标。空栈没有栈顶元素，故约定 `top` 为 `-1`；栈底位置固定为下标 `0`。这样，栈中元素个数是 `top + 1`：既不用单独存长度，也不会出现「长度与栈顶位置对不上」的不一致状态。

进栈先把 `top` 加 `1` 指向新槽位，再写入元素；出栈先读出 `data[top]`，再把 `top` 减 `1`。次序不能颠倒：进栈若先写 `data[top]` 再加一，会覆盖原栈顶；出栈若先减一再读，会漏掉栈顶。

由于数组容量固定，进栈前必须检查是否还有空槽。已满时再进栈叫**上溢**；空栈时还想出栈叫**下溢**。换成动态链栈可以去掉固定槽数的限制，却不能保证内存分配一定成功；空栈不能出栈这一点也没有改变。

### 接口约定

`top` 的取值范围是 `[-1, SEQ_CAPACITY - 1]`，有效区间是 `data[0..top]`，空栈时 `top` 为 `-1`。这些是不变量，任何操作结束后都成立。

| 接口 | 参数与结果 |
| --- | --- |
| `seq_init` | 令 `top = -1`，既可初始化，也可将已有顺序栈置空；数组里残留的值不再是有效元素。 |
| `seq_empty`、`seq_length` | 查询状态；`seq_length` 返回元素个数，即 `top + 1`。 |
| `seq_push` | 栈满（上溢）时返回 `false`，栈不变。 |
| `seq_pop`、`seq_peek` | 空栈（下溢）时返回 `false`，不写出参，栈不变；成功时把栈顶元素写入输出参数，`seq_peek` 不修改栈。 |

输出参数不得与栈的存储重叠；凡返回 `false`，都不改变栈或输出值。

### 代码实现

```c
#include <stdbool.h>

#define SEQ_CAPACITY 1024

typedef struct
{
    int data[SEQ_CAPACITY];
    int top;
} SeqStack;

void seq_init(SeqStack *stack)
{
    stack->top = -1;
}

bool seq_empty(const SeqStack *stack)
{
    return stack->top < 0;
}

int seq_length(const SeqStack *stack)
{
    return stack->top + 1;
}

bool seq_push(SeqStack *stack, int value)
{
    if (stack->top >= SEQ_CAPACITY - 1)
    {
        return false;
    }
    ++stack->top;
    stack->data[stack->top] = value;
    return true;
}

bool seq_pop(SeqStack *stack, int *out)
{
    if (stack->top < 0)
    {
        return false;
    }
    *out = stack->data[stack->top];
    --stack->top;
    return true;
}

bool seq_peek(const SeqStack *stack, int *out)
{
    if (stack->top < 0)
    {
        return false;
    }
    *out = stack->data[stack->top];
    return true;
}
```

`seq_push` 的失败路径不做任何修改，这是「失败时栈不变」这一契约的实现方式：检查在写之前完成，写本身不可能失败。`seq_peek` 与 `seq_pop` 读出的是同一个值，区别只在是否移动 `top`；因此验证取栈顶逻辑时，可以先 `peek` 再 `pop`，两次读到的值应当相同。

### 复杂度分析

顺序栈的所有操作都只访问栈顶位置，不依赖栈中已有的元素个数，因此进栈、出栈、取栈顶、判空、求长度都是 $\Theta(1)$。这里没有「定位」与「定位后工作」的拆分：栈顶位置由 `top` 直接给出，不需要查找。代价集中在容量上——容量在编译期固定，无法按需增长，这是用连续存储换简单性付出的代价，共享栈正是为了缓解这一点。

## 共享栈

### 算法思想：两栈共用一块空间

同时使用两个容量固定的顺序栈时，可能出现一个栈已经上溢、另一个栈还剩大量空间的情况。只要两个栈的元素总数不超过空间总量，这种浪费本来可以避免。做法是**让两个栈共享同一个数组：两个栈底分别固定在数组两端，栈顶向中间延伸**。这样，空闲空间不预先划分给任何一个栈，哪一边需要，就向中间占用一格。

以容量为 `6` 的共享数组为例，左栈压入 `4`、`7`，右栈压入 `9` 之后，布局如下：

![共享栈：左栈底在下标 0 向右生长，右栈底在下标 5 向左生长，中间的空槽属于任何一个栈](images/shared-stack.svg)

图中左栈占据下标 `0`、`1`，栈顶是下标 `1` 的 `7`；右栈占据下标 `5`，栈顶是 `9`；下标 `2` 到 `4` 是空闲槽，**不属于任何一个栈**。此后无论左栈进栈（占用下标 `2`）还是右栈进栈（占用下标 `4`），用的都是同一段空闲空间。只有当两个栈顶相邻——`left_top + 1 == right_top`——时，空间才真正用尽；此时两个栈的元素总数恰好等于容量，不存在「一个溢出而另一个空闲」的浪费。

栈空、栈满的判定也要分侧讨论，这是本节的易混淆点：

| 状态 | 左栈 | 右栈 |
| --- | --- | --- |
| 初始化（空） | `left_top = -1` | `right_top = SHARED_CAPACITY` |
| 空栈条件 | `left_top < 0` | `right_top >= SHARED_CAPACITY` |
| 进栈动作 | `++left_top` 后写入 | `--right_top` 后写入 |
| 出栈动作 | 读出后 `--left_top` | 读出后 `++right_top` |

满栈条件不分侧：`left_top + 1 == right_top`。右栈的空条件用 `>=` 而不是 `==`，是因为不变量保证 `right_top` 不会超过 `SHARED_CAPACITY`，用 `>=` 可以同时容忍非法态下不越界读；同样，进栈检查放在指针移动之前，失败时两个栈顶都不动。

### 接口约定

任一时刻，左栈占 `data[0..left_top]`，右栈占 `data[right_top..SHARED_CAPACITY - 1]`，恒有 `left_top < right_top`。

| 接口 | 参数与结果 |
| --- | --- |
| `shared_init` | 初始化调用者提供的共享栈，两栈均为空。 |
| `shared_empty_left` 等四个查询 | 分侧判空、分侧求长度；长度之和不超过 `SHARED_CAPACITY`。 |
| `shared_push_left` 等两个进栈 | 全满（`left_top + 1 == right_top`）时返回 `false`，两个栈都不变。 |
| `shared_pop_left` 等两个出栈、两个取顶 | 该侧为空时返回 `false`，不写出参；成功时只影响该侧，另一侧的内容与栈顶位置不变。 |

凡返回 `false`，两个栈与输出值都不变。特别地，向已满的共享栈进栈失败时，**另一侧**也必须保持可用：失败之后另一侧的出栈、取顶应返回与之前相同的元素。

### 代码实现

```c
#define SHARED_CAPACITY 1024

typedef struct
{
    int data[SHARED_CAPACITY];
    int left_top;
    int right_top;
} SharedStack;

void shared_init(SharedStack *stack)
{
    stack->left_top = -1;
    stack->right_top = SHARED_CAPACITY;
}

bool shared_empty_left(const SharedStack *stack)
{
    return stack->left_top < 0;
}

bool shared_empty_right(const SharedStack *stack)
{
    return stack->right_top >= SHARED_CAPACITY;
}

int shared_length_left(const SharedStack *stack)
{
    return stack->left_top + 1;
}

int shared_length_right(const SharedStack *stack)
{
    return SHARED_CAPACITY - stack->right_top;
}

static bool shared_full(const SharedStack *stack)
{
    return stack->left_top + 1 == stack->right_top;
}

bool shared_push_left(SharedStack *stack, int value)
{
    if (shared_full(stack))
    {
        return false;
    }
    ++stack->left_top;
    stack->data[stack->left_top] = value;
    return true;
}

bool shared_push_right(SharedStack *stack, int value)
{
    if (shared_full(stack))
    {
        return false;
    }
    --stack->right_top;
    stack->data[stack->right_top] = value;
    return true;
}

bool shared_pop_left(SharedStack *stack, int *out)
{
    if (stack->left_top < 0)
    {
        return false;
    }
    *out = stack->data[stack->left_top];
    --stack->left_top;
    return true;
}

bool shared_pop_right(SharedStack *stack, int *out)
{
    if (stack->right_top >= SHARED_CAPACITY)
    {
        return false;
    }
    *out = stack->data[stack->right_top];
    ++stack->right_top;
    return true;
}

bool shared_peek_left(const SharedStack *stack, int *out)
{
    if (stack->left_top < 0)
    {
        return false;
    }
    *out = stack->data[stack->left_top];
    return true;
}

bool shared_peek_right(const SharedStack *stack, int *out)
{
    if (stack->right_top >= SHARED_CAPACITY)
    {
        return false;
    }
    *out = stack->data[stack->right_top];
    return true;
}
```

满栈检查提取为内部函数 `shared_full`，让两个进栈操作共享同一条边界判定。这样边界条件只出现一次，不会出现一侧用 `+1`、另一侧用 `+2` 之类的不一致。注意出栈、取顶的失败条件不能复用这个函数：满与空是两个方向的边界，判定各不相同。

### 复杂度分析

与两个独立的顺序栈一样，共享栈的所有操作都是 $\Theta(1)$。共享改变的不是时间，而是**空间利用**：容量为 $C$ 的数组可以容纳总数不超过 $C$ 的任意分布，而两个容量各为 $C/2$ 的独立栈只允许每侧不超过 $C/2$。代价是两侧共用满栈条件，任何一侧的大量进栈都可能让另一侧提前失败——共享栈适合两侧总量有界、但各占多少不可预知的场景。

## 链栈

如果无法预估元素个数，又不希望提前占用一整块数组，可以在每次进栈时才申请一个结点。用链表表示的栈叫**链栈**。它不会因为数组槽位用完而拒绝进栈，但请求新结点时仍可能得不到内存。

### 算法思想：栈顶即表头

为什么把栈顶放在单链表的表头？即使缓存了尾指针，要删掉尾结点，仍然要从前面寻找它的前驱。若改在表头进出，则进栈只需链接旧表头，出栈只需沿一条 `next`，两步都不必遍历。以依次进栈 `4, 7, 9` 为例：

| 操作 | 链（左为栈顶） |
| --- | --- |
| `push(4)` | `4 → NULL` |
| `push(7)` | `7 → 4 → NULL` |
| `push(9)` | `9 → 7 → 4 → NULL` |

出栈时摘下链首 `9`，新的栈顶是它的后继 `7`——正好是 `9` 进栈之前的旧栈顶。这解释了为什么链栈不需要栈底指针：恢复「上一个栈顶」所需的信息已经存在被删结点的 `next` 里，先读后删即可。

与第 2 章的单链表一样，链栈有**带头结点**与**不带头结点**两种组织方式，这是本节的对照点：

| | 带头结点 | 不带头结点 |
| --- | --- | --- |
| 空栈的表示 | 哨兵结点的 `next` 为 `NULL` | 头指针本身为 `NULL` |
| 进栈、出栈是否改头指针 | 不改，只改哨兵的 `next` | 改，栈对象本身可能被替换 |
| 调用方式 | 传哨兵地址即可 | 需要传头指针的指针 |
| 额外代价 | 一个没有载荷的结点 | 无 |

### 接口约定：带头结点的链栈

调用者提供一个 `LinkNode` 作为**哨兵结点**，其生命期须覆盖栈的全部使用过程。数据结点由栈负责释放；本章以 `int` 表示长度，约定元素数不超过 `INT_MAX`。

| 接口 | 参数与结果 |
| --- | --- |
| `link_init` | 初始化调用者提供的哨兵结点，栈为空。 |
| `link_empty`、`link_length` | 查询状态；`link_length` 只数数据结点，遍历链表。 |
| `link_push` | 内存分配失败时返回 `false`，栈不变。 |
| `link_pop`、`link_peek` | 空栈（下溢）时返回 `false`，不写出参；`seq` 一族的契约同样适用：失败时栈与输出值都不变。 |
| `link_clear` | 释放哨兵之后的全部数据结点，栈回到空态；哨兵结点本身由调用者处置。 |

哨兵结点没有载荷，其 `value` 字段不参与任何操作。

### 代码实现：带头结点的链栈

```c
#include <stdlib.h>

typedef struct LinkNode
{
    int value;
    struct LinkNode *next;
} LinkNode;

void link_init(LinkNode *sentinel)
{
    sentinel->next = NULL;
}

bool link_empty(const LinkNode *sentinel)
{
    return sentinel->next == NULL;
}

int link_length(const LinkNode *sentinel)
{
    int length = 0;
    for (const LinkNode *node = sentinel->next; node != NULL; node = node->next)
    {
        ++length;
    }
    return length;
}

bool link_push(LinkNode *sentinel, int value)
{
    LinkNode *node = malloc(sizeof(*node));
    if (node == NULL)
    {
        return false;
    }
    node->value = value;
    node->next = sentinel->next;
    sentinel->next = node;
    return true;
}

bool link_pop(LinkNode *sentinel, int *out)
{
    LinkNode *top = sentinel->next;
    if (top == NULL)
    {
        return false;
    }
    *out = top->value;
    sentinel->next = top->next;
    free(top);
    return true;
}

bool link_peek(const LinkNode *sentinel, int *out)
{
    if (sentinel->next == NULL)
    {
        return false;
    }
    *out = sentinel->next->value;
    return true;
}

void link_clear(LinkNode *sentinel)
{
    LinkNode *node = sentinel->next;
    while (node != NULL)
    {
        LinkNode *next = node->next;
        free(node);
        node = next;
    }
    sentinel->next = NULL;
}
```

`link_push` 先分配结点、后改链，因此分配失败时栈保持原样——这正是契约中「失败时栈不变」的实现。`link_pop` 的三步有固定次序：先读出载荷与后继，再改链，最后释放结点。若先 `free(top)` 再读 `top->next`，读的就是已释放内存。`link_clear` 在释放每个结点前保存后继，理由相同。

### 接口约定与代码实现：不带头结点的链栈

不带头结点时，栈对象就是一个指向栈顶结点的指针，空栈用 `NULL` 表示。由于进栈、出栈会替换这个指针本身，调用者必须传入指针的地址；查询接口接收头指针的值即可。

| 接口 | 参数与结果 |
| --- | --- |
| `bare_init` | 把头指针置为 `NULL`。 |
| `bare_empty`、`bare_length` | 与带头结点版本语义相同。 |
| `bare_push`、`bare_pop`、`bare_peek` | 成败契约与带头结点版本相同，但前两个要传头指针的地址。 |
| `bare_clear` | 释放全部结点并把头指针置为 `NULL`。 |

```c
void bare_init(LinkNode **top)
{
    *top = NULL;
}

bool bare_empty(const LinkNode *top)
{
    return top == NULL;
}

int bare_length(const LinkNode *top)
{
    int length = 0;
    for (const LinkNode *node = top; node != NULL; node = node->next)
    {
        ++length;
    }
    return length;
}

bool bare_push(LinkNode **top, int value)
{
    LinkNode *node = malloc(sizeof(*node));
    if (node == NULL)
    {
        return false;
    }
    node->value = value;
    node->next = *top;
    *top = node;
    return true;
}

bool bare_pop(LinkNode **top, int *out)
{
    LinkNode *first = *top;
    if (first == NULL)
    {
        return false;
    }
    *out = first->value;
    *top = first->next;
    free(first);
    return true;
}

bool bare_peek(const LinkNode *top, int *out)
{
    if (top == NULL)
    {
        return false;
    }
    *out = top->value;
    return true;
}

void bare_clear(LinkNode **top)
{
    LinkNode *node = *top;
    while (node != NULL)
    {
        LinkNode *next = node->next;
        free(node);
        node = next;
    }
    *top = NULL;
}
```

对比两段代码可以看到，带头结点版本里 `sentinel->next` 出现的每个位置，在不带头结点版本里都换成了 `*top`；操作逻辑逐行对应。差别不在算法，而在**谁在持有栈顶**：哨兵结点持有，还是一个独立的头指针持有。带头结点让栈的位置固定（哨兵地址不变），不带头结点省去一个结点但要求调用者保管好头指针——选哪一种取决于使用场景，两者的接口契约保持一致正是为了方便替换。

### 复杂度分析

链栈的进栈、出栈、取栈顶、判空都只访问常数个结点；按一次分配或释放计为常数时间的模型，这些操作耗时 $O(1)$。求长度则要遍历全部 $n$ 个结点，耗时 $\Theta(n)$；清空也要逐个释放结点，耗时 $\Theta(n)$。若频繁查询长度，可以在栈对象中维护一个计数器。链栈不必预留空槽，代价是每个结点要多存一个链接，每次进栈还可能因分配失败而无法完成。

## 队列

栈解决了「后来先办」的问题，生活中更常见的却是「先来先办」：打印机的任务队列里，先提交的文档先打印；键盘缓冲区里，先按下的字符先被程序读到。这类场景需要一个与栈正好相反的结构。

**队列**是只允许在一端插入、在另一端删除的线性表，即另一种运算受限的线性结构。允许插入的一端称为**队尾**，允许删除的一端称为**队头**。队列遵循 FIFO（First In First Out，先进先出）的规则：入队最早的元素最先出队。队列中没有元素时称为**空队列**。

与栈一样，队列可以用顺序存储或链式存储实现。顺序队列要解决的独有难题是「假上溢」，由此引出循环队列；链队列则不存在容量上限。本节依次考察这两种存法，最后介绍两端都能存取的双端队列。

### 顺序队列与假上溢

最直接的存法是用数组依次摆放元素，并附设两个下标：`front` 指示队头，`rear` 指示队尾一侧。每次入队把元素写进数组尾部，每次出队从头部取走元素。例如依次入队 `1, 2, 3` 再出队两次，`front` 和 `rear` 都只向右移动，从不回头。

问题就出在这个「只向右走」上。设数组容量为 $5$：

| 操作 | 数组内容（`·` 表示已退出有效区间） | `front` 一侧 | `rear` 一侧 |
| --- | --- | --- | --- |
| 入队 `1, 2, 3, 4, 5` | `[1, 2, 3, 4, 5]` | 指向下标 `0` | 已到下标 `4` 之后 |
| 出队两次（取走 `1, 2`） | `[·, ·, 3, 4, 5]` | 指向下标 `2` | 不变 |
| 再入队 `6` | 无处可写 | — | 已经越界 |

此时下标 `0`、`1` 空着两个单元，队列里却只有三个元素，但 `rear` 已经走到数组尽头，无法继续入队。这种**队列中存在未用的存储单元、却不能继续入队**的现象称为**假上溢**——空间并没有真的用完，只是被「让」出来的位置浪费掉了。

有三种解决方法：

1. 发生假上溢时，把队列中的元素依次向前搬移到数组开头。每次搬移要动 $O(n)$ 个元素，而搬移本来可以避免；
2. 把数组设想成首尾相接的圆环，让下标绕回开头，形成**循环队列**；
3. 改用链式存储，即**链队列**，元素位置不再受数组边界限制。

方法 1 只是头痛医头，本节的重点是方法 2 和方法 3。

### 循环队列

把 `data[CAPACITY - 1]` 的下一个位置规定为 `data[0]`，数组就成了一个环。下标前进一步不再写作 `+ 1`，而是取模：

$$
\text{next}(i) = (i + 1) \bmod \text{CAPACITY}
$$

这样，`rear` 走到数组末尾后会绕回 `0`，刚才让出来的下标 `0`、`1` 就能重新投入使用，假上溢随之消失。出队一侧同理：`front` 也用同样的方式绕回。

#### 空与满的区分难题

取模带来一个新问题。本章采用如下的对称约定：`front` 就是队头元素所在的下标，`rear` 是**下一次入队要写入的位置**（即队尾元素的后一个位置）。

- 空队列时，队头不存在、队尾也不存在，`front == rear`；
- 可是当整个环被装满时，`rear` 绕了一圈也会追上 `front`，同样有 `front == rear`。

单看两个下标，「空」和「满」无法区分，必须额外补充信息。教材中常见的三种补充方案是易混淆点，先对照再逐一展开：

| 方案 | 补充的信息 | 可用容量 | 判空 | 判满 |
| --- | --- | --- | --- | --- |
| 留一格（牺牲单元） | 无，靠空出一个单元错开 | `CAPACITY - 1` | `rear == front` | `(rear + 1) % CAPACITY == front` |
| `tag` 标志 | 上一次操作是入队还是出队 | `CAPACITY` | 下标相等且 `tag` 标记为出队 | 下标相等且 `tag` 标记为入队 |
| 长度法 | 元素个数 `length` | `CAPACITY` | `length == 0` | `length == CAPACITY` |

差别在于如何解释「下一次写入位置与队头重合」：留一格法禁止写到这一步，另两种则允许重合，用额外的信息判断队列是否已满。

#### 留一格法：牺牲一个单元

##### 算法思想

既然装满时 `rear` 会撞上 `front`，那就干脆不许装满：任何时候都至少空出一个单元，规定「`rear` 再走一步就追上 `front`」为满。这样空队列的 `rear == front` 与满队列的 `(rear + 1) % CAPACITY == front` 就错开了。被牺牲的这个单元并不固定在某一个下标上，而是随着入队、出队在环上游动。

用一个 $5$ 格的环走一遍。下图为某时刻的队列快照：

![5 格循环队列：front 为 3 指向队头 7，rear 为 1 是下一写入位置](images/ring-queue.svg)

读这张图的方法是「从 `front` 出发，沿环走到 `rear` 之前为止」：`front = 3`，所以队头是 `data[3]` 中的 `7`；顺时针下一格 `data[4]` 是 `9`；再往下越过了数组末尾，绕回 `data[0]` 是 `4`；`rear = 1` 说明 `4` 已经是队尾，`data[1]` 是下一次入队要写入的位置。于是逻辑顺序是 `7, 9, 4`，共 $3$ 个元素——注意它们在数组里的物理顺序（`4` 在下标 `0`，`7`、`9` 在下标 `3`、`4`）与逻辑顺序并不一致，这正是「绕回」已经发生过的痕迹。用公式验证长度：

$$
(\text{rear} - \text{front} + \text{CAPACITY}) \bmod \text{CAPACITY} = (1 - 3 + 5) \bmod 5 = 3
$$

与数出来的元素个数一致。现在 `data[1]` 还能写，`data[2]` 则要留出：若在 `data[1]` 入队，`rear` 变为 `2`，下一步就会追上 `front = 3`，所以此时判满。若出队一次，`front` 变为 `4`，必须留出的格子随即变为 `data[3]`。这格始终位于队头在环上的前一个位置，不是固定报废某个数组单元。

##### 接口约定

队列存储由调用者提供，`ring_init` 只初始化下标，不清零数组。不变量：空出一个单元，`front` 指向队头元素，`rear` 指向下一写入位置。各接口行为如下。

| 接口 | 参数与结果 |
| --- | --- |
| `ring_init`、`ring_clear` | 初始化或置空调用者提供的队列；清空只复位下标，不擦除旧值。 |
| `ring_empty`、`ring_length` | 查询性质；长度公式已含绕回修正。 |
| `ring_enqueue` | 队列满时失败，队列不变；否则写入 `rear` 处并推进 `rear`。 |
| `ring_dequeue`、`ring_front` | 队空时失败，不写输出参数；成功时输出参数取走队头值，出队额外推进 `front`。`out` 须指向有效的 `int`。 |

凡返回 `false`，队列与输出参数均不变。

##### 代码实现

```c
#include <stdbool.h>

#define RING_CAPACITY 6

typedef struct
{
    int data[RING_CAPACITY];
    int front;
    int rear;
} RingQueue;

void ring_init(RingQueue *queue)
{
    queue->front = 0;
    queue->rear = 0;
}

void ring_clear(RingQueue *queue)
{
    queue->front = queue->rear;
}

bool ring_empty(const RingQueue *queue)
{
    return queue->rear == queue->front;
}

int ring_length(const RingQueue *queue)
{
    return (queue->rear - queue->front + RING_CAPACITY) % RING_CAPACITY;
}

bool ring_enqueue(RingQueue *queue, int value)
{
    if ((queue->rear + 1) % RING_CAPACITY == queue->front)
    {
        return false;
    }
    queue->data[queue->rear] = value;
    queue->rear = (queue->rear + 1) % RING_CAPACITY;
    return true;
}

bool ring_dequeue(RingQueue *queue, int *out)
{
    if (ring_empty(queue))
    {
        return false;
    }
    *out = queue->data[queue->front];
    queue->front = (queue->front + 1) % RING_CAPACITY;
    return true;
}

bool ring_front(const RingQueue *queue, int *out)
{
    if (ring_empty(queue))
    {
        return false;
    }
    *out = queue->data[queue->front];
    return true;
}
```

两处细节值得注意。其一，写入发生在 `rear` 指向的位置而不是 `rear + 1`：因为约定 `rear` 本身就是「下一写入位置」，入队只需先写再推进。其二，`ring_clear` 把 `front` 对齐到 `rear`（而非都写死为 `0`）即可置空——只要两者相等就是空队，旧值留在数组中不属于有效区间，无须擦除。

##### 复杂度分析

判空、求长度、入队、出队、取队头和复位都只做常数次下标操作，耗时 $O(1)$。环绕只是下标变化，不再需要移动元素。容量为 $C$ 的数组最多同时存 $C-1$ 项。

#### `tag` 标志法：记录上一次操作

##### 算法思想

空和满的唯一分歧发生在 `front == rear` 时，而这个状态只可能由两种方式到达：入队把 `rear` 推到 `front`（满），或出队把 `front` 推到 `rear`（空）。只要记住**最近一次使两指针相等的操作是哪一种**，就能区分两者。设 `tag` 在每次入队后置为 `1`、每次出队后置为 `0`，则下标相等时 `tag == 1` 为满、`tag == 0` 为空。

这个方案的环可以用满全部 `CAPACITY` 个单元，代价是每个操作都要顺手维护标志。完整实现如下，接口约定与留一格法相同。

##### 代码实现

```c
#define FLAG_CAPACITY 6

typedef struct
{
    int data[FLAG_CAPACITY];
    int front;
    int rear;
    int tag;
} FlagQueue;

void flag_init(FlagQueue *queue)
{
    queue->front = 0;
    queue->rear = 0;
    queue->tag = 0;
}

void flag_clear(FlagQueue *queue)
{
    queue->front = queue->rear;
    queue->tag = 0;
}

bool flag_empty(const FlagQueue *queue)
{
    return queue->rear == queue->front && queue->tag == 0;
}

bool flag_full(const FlagQueue *queue)
{
    return queue->rear == queue->front && queue->tag == 1;
}

bool flag_enqueue(FlagQueue *queue, int value)
{
    if (flag_full(queue))
    {
        return false;
    }
    queue->data[queue->rear] = value;
    queue->rear = (queue->rear + 1) % FLAG_CAPACITY;
    queue->tag = 1;
    return true;
}

bool flag_dequeue(FlagQueue *queue, int *out)
{
    if (flag_empty(queue))
    {
        return false;
    }
    *out = queue->data[queue->front];
    queue->front = (queue->front + 1) % FLAG_CAPACITY;
    queue->tag = 0;
    return true;
}

bool flag_front(const FlagQueue *queue, int *out)
{
    if (flag_empty(queue))
    {
        return false;
    }
    *out = queue->data[queue->front];
    return true;
}
```

注意 `tag` 的更新无条件地跟随每一次入队、出队，而不只在两指针相等时更新：标志刻画的是「若两指针相等，那是谁造成的」，平时它是什么值并不影响判断。

#### 长度法：直接记录元素个数

##### 算法思想

既然无法从下标关系推断队列里是 $0$ 个还是 `CAPACITY` 个元素，最直接的办法就是再加一个 `length` 字段记住答案。此时 `rear` 甚至可以省掉：下一写入位置总能由 `(front + length) % CAPACITY` 算出。长度法同样用满全部容量，而且求长度从「算公式」退化为「读字段」。

##### 接口约定

存储由调用者提供。不变量：`front` 指向队头元素，`length` 是元素个数，队尾后位置由 `front` 与 `length` 推出。`len_clear` 只复位计数与下标；`len_enqueue` 在满时、`len_dequeue` 与 `len_front` 在空时失败，队列与输出参数均不变。

##### 代码实现

```c
#define LEN_CAPACITY 6

typedef struct
{
    int data[LEN_CAPACITY];
    int front;
    int length;
} LenQueue;

void len_init(LenQueue *queue)
{
    queue->front = 0;
    queue->length = 0;
}

void len_clear(LenQueue *queue)
{
    queue->front = 0;
    queue->length = 0;
}

bool len_empty(const LenQueue *queue)
{
    return queue->length == 0;
}

bool len_full(const LenQueue *queue)
{
    return queue->length == LEN_CAPACITY;
}

int len_length(const LenQueue *queue)
{
    return queue->length;
}

bool len_enqueue(LenQueue *queue, int value)
{
    if (len_full(queue))
    {
        return false;
    }
    queue->data[(queue->front + queue->length) % LEN_CAPACITY] = value;
    queue->length++;
    return true;
}

bool len_dequeue(LenQueue *queue, int *out)
{
    if (len_empty(queue))
    {
        return false;
    }
    *out = queue->data[queue->front];
    queue->front = (queue->front + 1) % LEN_CAPACITY;
    queue->length--;
    return true;
}

bool len_front(const LenQueue *queue, int *out)
{
    if (len_empty(queue))
    {
        return false;
    }
    *out = queue->data[queue->front];
    return true;
}
```

入队的写入下标 `(front + length) % LEN_CAPACITY`，就是从队头跨过全部有效元素后抵达的第一格。出队时不必改队尾：`front` 前进一步、`length` 减一，两者之和在环上不变。例如容量为 `6`，`front = 5`、`length = 2` 时，两个元素在下标 `5` 和 `0`，下一写入位置为 `1`；取走下标 `5` 的元素后，`front = 0`、`length = 1`，下一写入位置仍为 `1`。

##### 复杂度分析

三种方案的入队、出队、查看队头都只需 $O(1)$ 时间。与留一格法相比，标志法多存一个标志，换回一个可用槽位；长度法则以 `length` 代替 `rear`，字段数没有增加，且能直接读出元素个数。

### 双端队列

有时一端的限制仍然太死。滑动窗口求最大值时，既要在队尾压入新元素，又要从队尾弹出不可能再成为最大值的旧元素，还要从队头移除滑出窗口的元素——两端都要删除。这类场景需要**双端队列**（deque，double-ended queue）：插入和删除在表的两端都被允许的线性表。

双端队列本身不规定实现方式，可以用循环数组（两端的下标都按环推进），也可以用双向链表。它的两种**受限变体**是常考的易混淆点：

| 变体 | 一端允许 | 另一端允许 |
| --- | --- | --- |
| 输入受限的双端队列 | 插入和删除 | 只允许删除 |
| 输出受限的双端队列 | 插入和删除 | 只允许插入 |

记忆口径是「受限的是哪类操作」：输入受限只有一个入口，但两端都能出；输出受限恰好相反。以输入受限为例，让 `1, 2, 3` 依次从左端进，队中从左到右是 `3, 2, 1`。可以左取 `3`、右取 `1`、再取 `2`。若这是栈，第一步取走 `3` 后就只能取 `2`：正是多出的那个出口，让同样的输入有了新的出队次序。

循环数组实现的双端队列见本章「必考模板」第 7 段；用它求滑动窗口最大值见思考题五。

### 链队列

本章的定长循环数组解决了假上溢，但不能超过预定容量。若无法预知元素峰值，可以改用**链队列**：在单链表的尾部插入、头部删除，按需分配结点。它不受固定槽数限制，但仍须处理分配失败。

```c
typedef struct QueueNode
{
    int data;
    struct QueueNode *next;
} QueueNode;

typedef struct
{
    QueueNode *front;
    QueueNode *rear;
} LinkQueue;
```

#### 算法思想

与链表一章同理，附加一个不存数据的**头结点**（哨兵）：`front` 始终指向头结点，首个数据结点（若存在）是 `front->next`；`rear` 指向最后一个数据结点，队列为空时指向头结点本身。于是判空条件为 `front == rear`。

入队在表尾进行：新结点接到 `rear->next` 之后，`rear` 前进到新结点。出队在表头进行：摘下 `front->next` 指向的首个数据结点。后一个操作藏着链队列最易犯的错误——**删至空时 `rear` 必须跟着复位**。用一个具体例子演一遍错误后果：队列中只有 `7` 一个元素，`rear` 指向存 `7` 的结点。出队摘下并释放这个结点后，若不处理 `rear`，它仍然指着已经 `free` 掉的内存；下一次入队执行 `rear->next = node`，就是向已释放内存写入。正确做法是在摘下首结点之后检查：若 `front->next == NULL`，说明刚才摘掉的是最后一个结点，须把 `rear` 退回头结点。

清空（置空）则是另一回事：要逐个释放全部数据结点，但**保留头结点**、`rear` 复位指向它，队列回到初始状态，可以继续入队复用。只有把队列本身也销毁时才连头结点一起释放。

#### 接口约定

| 接口 | 参数与结果 |
| --- | --- |
| `link_queue_init` | 初始化调用者提供的队列，为其分配头结点；分配失败时返回 `false`，队列不可使用，调用者无须清理。 |
| `link_queue_enqueue` | 仅因内存分配失败而失败，此时队列不变。 |
| `link_queue_dequeue`、`link_queue_front` | 队空时失败，不写输出参数；成功时 `out` 取得队头值。`out` 须指向有效的 `int`。 |
| `link_queue_clear` | 释放全部数据结点，保留头结点，队列恢复为空，可继续复用。 |
| `link_queue_destroy` | 在清空之上再释放头结点；此后不得再使用该队列。 |

数据结点的所有权始终在队列内部：调用者拿到的是值的副本，不是结点。

#### 代码实现

```c
#include <stdlib.h>

bool link_queue_init(LinkQueue *queue)
{
    QueueNode *sentinel = malloc(sizeof(*sentinel));
    if (sentinel == NULL)
    {
        return false;
    }
    sentinel->next = NULL;
    queue->front = sentinel;
    queue->rear = sentinel;
    return true;
}

bool link_queue_empty(const LinkQueue *queue)
{
    return queue->front == queue->rear;
}

bool link_queue_enqueue(LinkQueue *queue, int value)
{
    QueueNode *node = malloc(sizeof(*node));
    if (node == NULL)
    {
        return false;
    }
    node->data = value;
    node->next = NULL;
    queue->rear->next = node;
    queue->rear = node;
    return true;
}

bool link_queue_dequeue(LinkQueue *queue, int *out)
{
    if (link_queue_empty(queue))
    {
        return false;
    }
    QueueNode *first = queue->front->next;
    *out = first->data;
    queue->front->next = first->next;
    if (first->next == NULL)
    {
        queue->rear = queue->front;
    }
    free(first);
    return true;
}

bool link_queue_front(const LinkQueue *queue, int *out)
{
    if (link_queue_empty(queue))
    {
        return false;
    }
    *out = queue->front->next->data;
    return true;
}

void link_queue_clear(LinkQueue *queue)
{
    QueueNode *node = queue->front->next;
    while (node != NULL)
    {
        QueueNode *next = node->next;
        free(node);
        node = next;
    }
    queue->front->next = NULL;
    queue->rear = queue->front;
}

void link_queue_destroy(LinkQueue *queue)
{
    link_queue_clear(queue);
    free(queue->front);
}
```

出队中 `first->next == NULL` 的分支就是「删至空」的复位：摘掉的结点没有后继，说明队列即将变空，`rear` 必须退回头结点。这个判断要写在改链之后、释放之前读 `first->next`——释放之后再读就是悬垂访问。`link_queue_clear` 从首个数据结点起逐个释放，头结点留在原位，因此清空后的队列与刚初始化的队列状态完全相同。

#### 复杂度分析

头尾指针直接给出操作位置，无须遍历。按一次分配或释放计为常数时间，入队、出队、取队头和判空都是 $O(1)$；清空与销毁要逐结点释放，耗时 $O(n)$。链队列没有预留容量，但每个数据结点要多存一个链接。

## 应用：表达式里，什么应该先出栈？

读到 `8 - 3` 时，能马上算成 `5` 吗？如果后面是 `- 2`，可以；如果后面是 `* 2`，就太早了。**中缀表达式**把运算符写在两个操作数中间，读到运算符与真正执行它，并不总是同一时刻。栈用来暂存「已读到、但还不能做」的运算。

### 中缀求值：等右边准备好，再结算左边

约定只讨论非负整数字面量、二元 `+ - * /` 和成对的圆括号；`12` 是一个操作数，不是两个。减法可以产生负的中间结果；整数除法按 C11 向零截断，除数不能为零。这里不处理 `-3` 中的一元负号。

准备两个栈：**操作数栈**存已经得到的值，**运算符栈**存待执行的符号。以 `8 - 3 * (4 - 2)` 为例，下表的栈顶都在右侧：

| 已处理到 | 操作数栈 | 运算符栈 | 为什么这样做 |
| --- | --- | --- | --- |
| `8 - 3` | `8 3` | `-` | 先记下减号，右边可能还没读完 |
| `* (` | `8 3` | `- * (` | 乘法先于减法；左括号为内层划出边界 |
| `4 - 2` | `8 3 4 2` | `- * ( -` | 内层减号不能让栈在左括号之外结算 |
| `)` | `8 3 2` | `- *` | 先算 `4 - 2`，然后丢弃成对的括号 |
| 输入结束 | `2` | 空 | 先算 `3 * 2`，再算 `8 - 6` |

扫描规则可以从这个例子直接读出来：

1. 遇到操作数就压入值栈；遇到 `(` 就压入符号栈。
2. 遇到二元运算符时，只要栈顶也是运算符，且优先级**高于或等于**当前符号，就结算一次，再比较同一个当前符号。最后才压入当前符号。这里的「等于也结算」来自四则运算的**左结合性**：`8 - 3 - 2` 是 `(8 - 3) - 2 = 3`，不是 `8 - (3 - 2) = 7`。
3. 遇到 `)`，反复结算到最近的 `(`，弹出 `(` 而不做算术。输入结束时结算剩余运算符。教材常写的 `#` 是输入边界标记，不是需要参与计算的运算符。

**结算一次**指：取出一个运算符，先弹出右操作数，再弹出左操作数，计算 `左 运算符 右`，结果重新入栈。若顺序颠倒，连 `4 - 2` 都会算成 `-2`。以上按合法表达式讲解；若要接受外部文本，还须检查操作数与运算符交替出现、括号配对、操作数足够，以及算术结果可表示。结束时应恰好剩一个值。

### 中缀转后缀：把「现在结算」改成「现在输出」

如果我们不是立即求值，而是想把运算次序记录下来呢？沿用同一个运算符栈：**遇到数就输出数，原本要结算某个运算符时就输出该符号**。括号只负责控制弹栈，不进入输出。这种把符号放在两个操作数之后的记法叫**后缀表达式**。

例如，`8 - 3 * (4 - 2)` 中先后执行的符号是内层 `-`、`*`、外层 `-`，后缀形式为 `8 3 4 2 - * -`。为了保留多位数的边界，用空格分隔记号。再看一个有嵌套括号的例子：`8 + (1 + 2 * (3 - 4) + 5) - 6` 转为 `8 1 2 3 4 - * + 5 + + 6 -`，结果为 `6`。

**后缀求值只用值栈。** 从左往右读；数入栈，运算符则取栈顶两个数结算。以 `12 3 2 - /` 为例，读完三个数时栈为 `[12, 3, 2]`；遇 `-` 后留下 `[12, 1]`，遇 `/` 后留下 `[12]`。没有括号，也不比较优先级，因为记号次序已经编码了「什么时候做」。

#### 复杂度分析

设输入有 $n$ 个记号、$m$ 个字符。每个记号至多进出各自的栈一次；若把读取一个记号也视为常数时间，三种算法都花 $O(n)$ 时间。本章的代码接收字符串，还要逐字符跳过空格、读出记号，完整处理一次输入花 $O(m)$ 时间。栈最多暂存 $O(n)$ 个记号；后缀序列也有 $O(n)$ 个记号，写成字符串最多占 $O(m)$ 字节。

## 应用：把最先算出的数字最后写出

把十进制 `83` 转成八进制，第一次除以 `8` 得商 `10`、余 `3`。这个 `3` 是**个位**，不是写在最左边的数字。继续用商去除，余数依次为 `2`、`1`；倒过来读得 `123`。验算：$1\times8^2+2\times8+3=83$。产生顺序与输出顺序恰好相反，正适合用栈。

每一轮把余数对应的字符压栈，再以商替代当前数；商为零后依次弹栈即可。输入本来就是零时，仍应执行一次取余，得到 `"0"` 而不是空串。

### 接口约定

`format_unsigned` 接收无符号整数、基数和调用者提供的可写缓冲区。支持基数 2～16，数字 10～15 写作 `A`～`F`。`capacity` 按字节计，包含结尾的 `\0`；非法基数或缓冲区太小返回 `false`，不改写缓冲区。转换与打印分开，调用者可以自行决定怎样使用字符串。

```c
#include <limits.h>
#include <stddef.h>

bool format_unsigned(unsigned int value, unsigned int base, char *out, size_t capacity)
{
    if (base < 2 || base > 16)
    {
        return false;
    }
    static const char digits[] = "0123456789ABCDEF";
    char stack[sizeof(value) * CHAR_BIT];
    size_t length = 0;
    do
    {
        stack[length++] = digits[value % base];
        value /= base;
    } while (value != 0);

    if (capacity <= length)
    {
        return false;
    }
    while (length > 0)
    {
        *out++ = stack[--length];
    }
    *out = '\0';
    return true;
}
```

### 复杂度分析

设结果有 $k$ 位。每位对应一次取余和一次输出，时间为 $\Theta(k)$。栈实际使用 $k$ 个槽；实现为最坏情况（二进制）预留了 `unsigned int` 的位数个槽，在固定位宽机器上是常量大小。

## 从函数调用回到栈：递归一定要手写栈吗？

先看 `factorial(4)`。调用者把 `factorial(3)` 交给下一层时，自己还欠着一次「把结果乘以 `4`」。下一层又欠着一次「乘以 `3`」。最后欠下的工作最先偿还，这正是调用栈派上用场的地方。

| 写法 | `4!` 下降过程中的状态 | 从下一层返回后 |
| --- | --- | --- |
| 普通递归 | `4 × (3 × (2 × 1))` | 各层依次完成尚未做的乘法 |
| 尾递归 | `(n, acc)` 从 `(4, 1)` 变为 `(3, 4)`、`(2, 12)`、`(1, 24)` | 直接交还累积值，不再加工 |

第二种写法把工作提前了：进入下一层前，乘积已经记在 `acc` 里。在末尾调用自身、把其结果直接返回，就是**尾递归**。这里把「以新参数再调用」改成「更新变量，开始下一轮」，就能得到等价的循环。C11 不保证尾调用优化；想保证不随 $n$ 增长调用深度，就直接写循环。约定 $0!=1$。

再看斐波那契数列，$F_0=0,F_1=1,F_n=F_{n-1}+F_{n-2}$。照定义求 $F_5$ 时，$F_4$ 和 $F_3$ 两条分支都会再求 $F_2$；朴素递归反复计算相同子问题，时间按指数增长。这里不是简单地把某个尾调用换成跳转，而是改变求解顺序：从小到大，只留一对相邻结果。`(0, 1) → (1, 1) → (1, 2) → (2, 3) → (3, 5)`，最后一对的第二项就是 $F_5$。只求到目标项，不额外求 $F_{n+1}$，否则可能在答案仍可表示时就溢出。

### 接口约定

下面两个函数的输入为非负整数，输出指针指向可写的 `unsigned long long`。若数学结果超出该类型范围就返回 `false`，不修改输出；在做乘法或加法**之前**检查界限。

```c
bool factorial(unsigned int n, unsigned long long *out)
{
    unsigned long long product = 1;
    while (n > 1)
    {
        if (product > ULLONG_MAX / n)
        {
            return false;
        }
        product *= n--;
    }
    *out = product;
    return true;
}

bool fibonacci(unsigned int n, unsigned long long *out)
{
    unsigned long long previous = 0;
    unsigned long long current = 1;
    if (n == 0)
    {
        *out = previous;
        return true;
    }
    while (n > 1)
    {
        if (previous > ULLONG_MAX - current)
        {
            return false;
        }
        unsigned long long next = previous + current;
        previous = current;
        current = next;
        --n;
    }
    *out = current;
    return true;
}
```

### 复杂度分析

在一次机器整数运算为常数的模型下，两种循环至多做 $O(n)$ 次工作，辅助空间均为 $O(1)$。相比之下，普通递归阶乘要保留 $O(n)$ 层调用；朴素递归斐波那契尽管总调用数按指数增长，同时存活的路径仍只有 $O(n)$ 层。可见，模拟尚未完成的调用可以用显式栈，但改变问题的求解方式，有时连这个栈也不再需要。

## 必考模板：八段可以默写的代码

本节把最常考的应用题整理成可以直接默写的代码。表达式三件套使用相同的记号切分规则：记号之间用空格分隔，运算符是二元 `+ - * /`，中缀式的圆括号也各自占一个记号。两个求值模板只接受非负整数字面量作为操作数；中缀转后缀只检查语法，不对操作数求值。

### 1. 括号匹配

#### 算法思想

只把三种左括号压栈；读到右括号时，栈顶必须是与之配对的左括号，否则立即失败。扫描结束时栈必须为空——`(()` 的问题不在中途，而在结束时还剩一个左括号。以 `([])` 为例：`(` 入栈，`[` 入栈，`]` 与栈顶 `[` 配对并弹出，`)` 与栈顶 `(` 配对并弹出，结束时栈空，匹配成功。`([)]` 在读到 `)` 时栈顶是 `[`，配对失败。

#### 接口约定

输入是以 `\0` 结尾的字符串；三种括号之外的字符一律忽略。嵌套深度超过 `BRACKET_CAPACITY` 时返回 `false`（本实现把「放不下」也视为不匹配）。函数不修改输入。

#### 代码实现

```c
#define BRACKET_CAPACITY 1024

bool bracket_match(const char *text)
{
    char stack[BRACKET_CAPACITY];
    int top = -1;
    for (int i = 0; text[i] != '\0'; ++i)
    {
        char c = text[i];
        if (c == '(' || c == '[' || c == '{')
        {
            if (top == BRACKET_CAPACITY - 1)
            {
                return false;
            }
            stack[++top] = c;
        }
        else if (c == ')' || c == ']' || c == '}')
        {
            if (top < 0)
            {
                return false;
            }
            char open = stack[top--];
            bool paired =
                (c == ')' && open == '(') || (c == ']' && open == '[') || (c == '}' && open == '{');
            if (!paired)
            {
                return false;
            }
        }
    }
    return top < 0;
}
```

#### 复杂度分析

设字符串长度为 $n$。每个字符至多入栈、出栈一次，时间 $O(n)$；栈的辅助空间为 $O(\text{深度})$，最坏 $O(n)$。

### 2. 中缀转后缀

#### 算法思想

沿用中缀求值的运算符栈，但把「结算」换成「输出」：遇到操作数直接输出；遇到运算符时，先输出栈中优先级**不低于**它、且未被 `(` 隔开的运算符，再压栈；遇到 `)` 时输出到最近的 `(` 为止并丢弃这一对括号。以 `8 - 3 * ( 4 - 2 )` 为例：读到 `*` 时栈顶是 `-`，`*` 优先级更高，不输出；读到 `)` 时只输出内层 `-`，丢弃左括号；输入结束时再依次输出 `*`、外层 `-`，得到 `8 3 4 2 - * -`。同优先级也输出的规则来自左结合性。

只检查括号配对还不够：`1 + ( ) 2` 的括号成对，但 `(` 后面还没有操作数就遇到了 `)`。转换和中缀求值都记住「下一步是否期待操作数」：起始、`(` 后以及二元运算符后，只能读到操作数或 `(`；操作数或 `)` 之后，只能读到二元运算符、与左括号配对的 `)`，或结束。用这条规则，也能在读到第二个操作数时拒绝 `1 2 +`。

#### 接口约定

`infix` 是以 `\0` 结尾的字符串，`out` 是有 `capacity` 个字节的可写缓冲区，两者不得重叠。只有单独成记号的 `(`、`)`、`+`、`-`、`*`、`/` 被视为括号或运算符，其余记号作为操作数原样复制，例如 `total + tax` 转为 `total tax +`。

表达式为空、记号次序非法、括号不配对，或总记号数（含括号）超过 `INFIX_TOKENS` 时返回 `false`。后缀字符串含结尾 `\0`，必须同时放得进内部缓冲区 `POSTFIX_CAPACITY` 和调用者提供的 `capacity`；否则也返回 `false`。只有确认成功后才复制完整结果，所以**失败时 `out` 不变**。

#### 代码实现

```c
#include <limits.h>
#include <stddef.h>
#include <string.h>

#define INFIX_TOKENS 256
#define POSTFIX_CAPACITY 1024

static int precedence(char op)
{
    if (op == '*' || op == '/')
    {
        return 2;
    }
    return 1;
}

static bool is_operator(char op)
{
    return op == '+' || op == '-' || op == '*' || op == '/';
}

static bool next_token(const char **cursor, const char **begin, size_t *count)
{
    const char *scan = *cursor;
    while (*scan == ' ')
    {
        ++scan;
    }
    if (*scan == '\0')
    {
        *cursor = scan;
        return false;
    }
    *begin = scan;
    while (*scan != '\0' && *scan != ' ')
    {
        ++scan;
    }
    *count = (size_t)(scan - *begin);
    *cursor = scan;
    return true;
}

static bool infix_token(const char *begin, size_t count, bool *expect_operand, char *symbol)
{
    char token = begin[0];
    if (count != 1 || (token != '(' && token != ')' && !is_operator(token)))
    {
        token = '\0';  // 用 '\0' 表示操作数，原记号仍由 begin 和 count 描述。
    }
    if (*expect_operand != (token == '(' || token == '\0'))
    {
        return false;
    }
    *expect_operand = token != ')' && token != '\0';
    *symbol = token;
    return true;
}

static bool parse_nonnegative(const char *text, size_t count, int *value)
{
    long long result = 0;
    for (size_t i = 0; i < count; ++i)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }
        result = result * 10 + (text[i] - '0');
        if (result > INT_MAX)
        {
            return false;
        }
    }
    *value = (int)result;
    return true;
}

static bool compute(char op, int left, int right, int *out)
{
    long long result = 0;
    switch (op)
    {
        case '+':
            result = (long long)left + right;
            break;
        case '-':
            result = (long long)left - right;
            break;
        case '*':
            result = (long long)left * right;
            break;
        case '/':
            if (right == 0)
            {
                return false;
            }
            result = (long long)left / right;
            break;
        default:
            return false;
    }
    if (result < INT_MIN || result > INT_MAX)
    {
        return false;
    }
    *out = (int)result;
    return true;
}

static bool append_token(char *out, size_t capacity, size_t *length, const char *token,
                         size_t count)
{
    size_t needed = (*length == 0 ? 0 : 1) + count + 1;
    if (*length + needed > capacity)
    {
        return false;
    }
    if (*length != 0)
    {
        out[(*length)++] = ' ';
    }
    for (size_t i = 0; i < count; ++i)
    {
        out[(*length)++] = token[i];
    }
    out[*length] = '\0';
    return true;
}

bool infix_to_postfix(const char *infix, char *out, size_t capacity)
{
    char ops[INFIX_TOKENS];
    char buffer[POSTFIX_CAPACITY];
    int top = -1;
    size_t length = 0;
    const char *cursor = infix;
    const char *begin = NULL;
    size_t count = 0;
    int tokens = 0;
    bool expect_operand = true;
    while (next_token(&cursor, &begin, &count))
    {
        char token = '\0';
        if (++tokens > INFIX_TOKENS || !infix_token(begin, count, &expect_operand, &token))
        {
            return false;
        }
        if (token == '(')
        {
            ops[++top] = token;
        }
        else if (token == ')')
        {
            while (top >= 0 && ops[top] != '(')
            {
                if (!append_token(buffer, POSTFIX_CAPACITY, &length, &ops[top], 1))
                {
                    return false;
                }
                --top;
            }
            if (top < 0)
            {
                return false;
            }
            --top;
        }
        else if (token != '\0')
        {
            while (top >= 0 && ops[top] != '(' && precedence(ops[top]) >= precedence(token))
            {
                if (!append_token(buffer, POSTFIX_CAPACITY, &length, &ops[top], 1))
                {
                    return false;
                }
                --top;
            }
            ops[++top] = token;
        }
        else if (!append_token(buffer, POSTFIX_CAPACITY, &length, begin, count))
        {
            return false;
        }
    }
    if (expect_operand)
    {
        return false;
    }
    while (top >= 0)
    {
        if (ops[top] == '(' || !append_token(buffer, POSTFIX_CAPACITY, &length, &ops[top], 1))
        {
            return false;
        }
        --top;
    }
    if (length + 1 > capacity)
    {
        return false;
    }
    memcpy(out, buffer, length + 1);
    return true;
}
```

#### 复杂度分析

设输入有 $n$ 个记号、$m$ 个字符。每个运算符至多入栈、出栈一次；找记号边界、拷贝操作数和写出后缀串还要逐字符处理。合法输入的时间为 $\Theta(m)$。运算符栈实际占用 $O(n)$ 个槽，内部结果串最多占 $O(m)$ 字节；代码分别预留 `INFIX_TOKENS` 个槽和 `POSTFIX_CAPACITY` 个字节。

### 3. 后缀表达式求值

#### 算法思想

后缀式已经用记号次序编码了「什么时候做」，所以**只需要一个值栈**，不比较优先级、不处理括号。从左往右读：操作数入栈；运算符则先弹出右操作数，再弹出左操作数，计算后把结果压回。以 `12 3 2 - /` 为例：读完三个数时栈为 `[12, 3, 2]`；遇 `-` 后留下 `[12, 1]`；遇 `/` 后留下 `[12]`。

#### 接口约定

输入记号用空格分隔。操作数须是不超过 `INT_MAX` 的非负整数；除数为零、运算结果超出 `int` 范围、操作数不足、结束时剩下的值不恰好一个，都返回 `false`，**此时 `*out` 不变**。

#### 代码实现

```c
bool postfix_eval(const char *postfix, int *out)
{
    int values[INFIX_TOKENS];
    int top = -1;
    const char *cursor = postfix;
    const char *begin = NULL;
    size_t count = 0;
    while (next_token(&cursor, &begin, &count))
    {
        int value = 0;
        if (count == 1 && is_operator(begin[0]))
        {
            if (top < 1)
            {
                return false;
            }
            int right = values[top--];
            int left = values[top--];
            if (!compute(begin[0], left, right, &value))
            {
                return false;
            }
        }
        else if (!parse_nonnegative(begin, count, &value))
        {
            return false;
        }
        if (top == INFIX_TOKENS - 1)
        {
            return false;
        }
        values[++top] = value;
    }
    if (top != 0)
    {
        return false;
    }
    *out = values[0];
    return true;
}
```

#### 复杂度分析

设输入有 $n$ 个记号、$m$ 个字符。每个记号至多入栈、出栈一次，每次算术是常数时间；加上切分记号及解析数字，合法输入的总时间为 $\Theta(m)$。值栈同时占用的槽数最坏为 $O(n)$，本实现固定预留 `INFIX_TOKENS` 个槽。

### 4. 中缀表达式求值（双栈）

#### 算法思想

值栈存已经得到的值，运算符栈存待执行的符号。沿用中缀转后缀的记号次序检查与弹栈时机，把「输出运算符」换回「结算」。「结算一次」必须**先弹右操作数、再弹左操作数**，否则 `4 - 2` 会算成 `-2`。

#### 接口约定

`infix` 是以 `\0` 结尾的字符串，记号用空格分隔；`out` 指向可写的 `int`，不得与输入重叠。操作数须是不超过 `INT_MAX` 的非负整数字面量。表达式为空、记号次序非法、括号不配对、任一栈超过 `INFIX_TOKENS` 个槽、除数为零或运算结果超出 `int` 范围时返回 `false`，**此时 `*out` 不变**。

#### 代码实现

```c
static bool settle(char *ops, int *op_top, int *values, int *value_top)
{
    char op = ops[(*op_top)--];
    if (*value_top < 1)
    {
        return false;
    }
    int right = values[(*value_top)--];
    int left = values[(*value_top)--];
    int result = 0;
    if (!compute(op, left, right, &result))
    {
        return false;
    }
    values[++(*value_top)] = result;
    return true;
}

bool infix_eval(const char *infix, int *out)
{
    int values[INFIX_TOKENS];
    char ops[INFIX_TOKENS];
    int value_top = -1;
    int op_top = -1;
    const char *cursor = infix;
    const char *begin = NULL;
    size_t count = 0;
    bool expect_operand = true;
    while (next_token(&cursor, &begin, &count))
    {
        char token = '\0';
        if (!infix_token(begin, count, &expect_operand, &token))
        {
            return false;
        }
        if (token == '(')
        {
            if (op_top == INFIX_TOKENS - 1)
            {
                return false;
            }
            ops[++op_top] = token;
        }
        else if (token == ')')
        {
            while (op_top >= 0 && ops[op_top] != '(')
            {
                if (!settle(ops, &op_top, values, &value_top))
                {
                    return false;
                }
            }
            if (op_top < 0)
            {
                return false;
            }
            --op_top;
        }
        else if (token != '\0')
        {
            while (op_top >= 0 && ops[op_top] != '(' &&
                   precedence(ops[op_top]) >= precedence(token))
            {
                if (!settle(ops, &op_top, values, &value_top))
                {
                    return false;
                }
            }
            if (op_top == INFIX_TOKENS - 1)
            {
                return false;
            }
            ops[++op_top] = token;
        }
        else
        {
            int value = 0;
            if (!parse_nonnegative(begin, count, &value) || value_top == INFIX_TOKENS - 1)
            {
                return false;
            }
            values[++value_top] = value;
        }
    }
    if (expect_operand)
    {
        return false;
    }
    while (op_top >= 0)
    {
        if (ops[op_top] == '(' || !settle(ops, &op_top, values, &value_top))
        {
            return false;
        }
    }
    if (value_top != 0)
    {
        return false;
    }
    *out = values[0];
    return true;
}
```

#### 复杂度分析

设输入有 $n$ 个记号、$m$ 个字符。每个记号至多进出各自的栈一次，每次结算是常数时间；加上切分记号及解析数字，合法输入的总时间为 $\Theta(m)$。两个栈同时占用的槽数最坏为 $O(n)$，本实现每个栈固定预留 `INFIX_TOKENS` 个槽。

### 5. 两个栈模拟一个队列

#### 算法思想

用两个顺序栈：`in` 负责入队，`out` 负责出队。入队直接压 `in`；出队时若 `out` 为空，就把 `in` 里的元素**全部**倒进 `out`——倒的过程中顺序恰好反转，于是 `out` 的栈顶就是最早入队的元素。以入队 `1, 2` 后出队为例：`in` 是 `[1, 2]`，倒进 `out` 后是 `[2, 1]`，`out` 的栈顶 `1` 正是队头。只要 `out` 还不是空的，就不必再倒，否则会破坏已有次序。

#### 接口约定

两个栈各有 `SEQ_CAPACITY` 个槽，队列最多可以存 `2 * SEQ_CAPACITY` 个元素，但能否入队只取决于 `in` 是否有空位：`in` 满时，哪怕 `out` 全空，`qbs_enqueue` 也返回 `false`，队列不变。此时先调用 `qbs_front`，可把满的 `in` 全部倒进空的 `out`；虽然队列长度没变，却又能向 `in` 入队。倒栈不会失败，因为目标栈为空，且两栈等容量。

`qbs_front` 不改变队列的逻辑内容，但可能倒栈，所以不能接收 `const` 队列。`qbs_front` 和 `qbs_dequeue` 的输出参数不得与队列存储重叠；队列为空时，两者都返回 `false`，不写输出。

#### 代码实现

```c
typedef struct
{
    SeqStack in;
    SeqStack out;
} QueueByStacks;

void qbs_init(QueueByStacks *queue)
{
    seq_init(&queue->in);
    seq_init(&queue->out);
}

bool qbs_empty(const QueueByStacks *queue)
{
    return seq_empty(&queue->in) && seq_empty(&queue->out);
}

int qbs_length(const QueueByStacks *queue)
{
    return seq_length(&queue->in) + seq_length(&queue->out);
}

static void qbs_transfer(QueueByStacks *queue)
{
    if (!seq_empty(&queue->out))
    {
        return;
    }
    int value = 0;
    while (seq_pop(&queue->in, &value))
    {
        seq_push(&queue->out, value);
    }
}

bool qbs_enqueue(QueueByStacks *queue, int value)
{
    return seq_push(&queue->in, value);
}

bool qbs_dequeue(QueueByStacks *queue, int *out)
{
    qbs_transfer(queue);
    return seq_pop(&queue->out, out);
}

bool qbs_front(QueueByStacks *queue, int *out)
{
    qbs_transfer(queue);
    return seq_peek(&queue->out, out);
}
```

#### 复杂度分析

入队 $O(1)$；出队与取队头**均摊** $O(1)$：每个成功入队的元素至多压入 `in` 一次、从 `in` 弹出并压入 `out` 一次、从 `out` 弹出一次。单次出队或取队头最坏是 $O(n)$（$n$ 个在队元素恰好都要倒栈），辅助空间为两个栈的固定容量。

### 6. 两个队列模拟一个栈

#### 算法思想

让 `main` 队列的**队头充当栈顶**。入栈时先把新元素放进空的 `helper`，再把 `main` 中原有的元素依次搬到 `helper` 后面，最后交换两个队列的名字——于是新元素成了 `main` 的队头。以依次入栈 `1, 2` 为例：入 `1` 后 `main = [1]`；入 `2` 时 `helper = [2]`，再把 `1` 搬到它后面得 `[2, 1]`，交换后 `main = [2, 1]`，队头 `2` 就是栈顶。出栈只需从 `main` 队头出队。

#### 接口约定

`helper` 在每次入栈结束时都是空队列，这是「先放新元素、再搬旧元素」顺序成立的前提。`main` 已满时入栈返回 `false`，栈不变；由于 `helper` 为空且 `main` 未满，搬移过程不会失败。

#### 代码实现

```c
typedef struct
{
    LenQueue main;
    LenQueue helper;
} StackByQueues;

void sbq_init(StackByQueues *stack)
{
    len_init(&stack->main);
    len_init(&stack->helper);
}

bool sbq_empty(const StackByQueues *stack)
{
    return len_empty(&stack->main);
}

int sbq_length(const StackByQueues *stack)
{
    return len_length(&stack->main);
}

bool sbq_push(StackByQueues *stack, int value)
{
    if (len_full(&stack->main) || !len_enqueue(&stack->helper, value))
    {
        return false;
    }
    int moved = 0;
    while (len_dequeue(&stack->main, &moved))
    {
        len_enqueue(&stack->helper, moved);
    }
    LenQueue swapped = stack->main;
    stack->main = stack->helper;
    stack->helper = swapped;
    return true;
}

bool sbq_pop(StackByQueues *stack, int *out)
{
    return len_dequeue(&stack->main, out);
}

bool sbq_peek(const StackByQueues *stack, int *out)
{
    return len_front(&stack->main, out);
}
```

#### 复杂度分析

出栈、取栈顶、判空、求长度都是 $O(1)$；入栈要把 `main` 的全部元素搬一遍，单次 $O(n)$，$n$ 次入栈共 $O(n^2)$。辅助空间是两个定长队列。

### 7. 双端队列（循环数组）

#### 算法思想

把数组看成环，用 `front` 记录队头下标、`length` 记录元素个数，于是队尾后一格是 `(front + length) % C`，队头前一格是 `(front - 1 + C) % C`。前端插入就把 `front` 倒退一格再写入，后端插入就写入队尾后一格；两种删除分别从两端收窄。记录 `length` 而不记录 `rear`，正是为了避开循环队列「空与满无法区分」的老问题。

#### 接口约定

`front` 指向队头元素，`length` 是元素个数，`0 <= length <= DEQUE_CAPACITY`。四种插入删除在空或满时返回 `false`，此时双端队列与输出参数都不变。

#### 代码实现

```c
#define DEQUE_CAPACITY 8

typedef struct
{
    int data[DEQUE_CAPACITY];
    int front;
    int length;
} Deque;

void deque_init(Deque *deque)
{
    deque->front = 0;
    deque->length = 0;
}

bool deque_empty(const Deque *deque)
{
    return deque->length == 0;
}

bool deque_full(const Deque *deque)
{
    return deque->length == DEQUE_CAPACITY;
}

int deque_length(const Deque *deque)
{
    return deque->length;
}

bool deque_push_back(Deque *deque, int value)
{
    if (deque_full(deque))
    {
        return false;
    }
    deque->data[(deque->front + deque->length) % DEQUE_CAPACITY] = value;
    ++deque->length;
    return true;
}

bool deque_push_front(Deque *deque, int value)
{
    if (deque_full(deque))
    {
        return false;
    }
    deque->front = (deque->front - 1 + DEQUE_CAPACITY) % DEQUE_CAPACITY;
    deque->data[deque->front] = value;
    ++deque->length;
    return true;
}

bool deque_pop_front(Deque *deque, int *out)
{
    if (deque_empty(deque))
    {
        return false;
    }
    *out = deque->data[deque->front];
    deque->front = (deque->front + 1) % DEQUE_CAPACITY;
    --deque->length;
    return true;
}

bool deque_pop_back(Deque *deque, int *out)
{
    if (deque_empty(deque))
    {
        return false;
    }
    *out = deque->data[(deque->front + deque->length - 1) % DEQUE_CAPACITY];
    --deque->length;
    return true;
}

bool deque_front(const Deque *deque, int *out)
{
    if (deque_empty(deque))
    {
        return false;
    }
    *out = deque->data[deque->front];
    return true;
}

bool deque_back(const Deque *deque, int *out)
{
    if (deque_empty(deque))
    {
        return false;
    }
    *out = deque->data[(deque->front + deque->length - 1) % DEQUE_CAPACITY];
    return true;
}
```

#### 复杂度分析

四种插入、删除与两种查看都只做常数次下标运算，$O(1)$；环绕靠取模完成，不需要搬移元素。容量固定为 `DEQUE_CAPACITY`。

### 8. 汉诺塔：把移动序列记下来

#### 算法思想

$n$ 个盘子的移动可以拆成三步：把上面 $n-1$ 个从 `from` 搬到 `via`，把最大的盘子从 `from` 搬到 `to`，再把 $n-1$ 个从 `via` 搬到 `to`。前一步和后一步是同一个问题、规模减一，这就是递归。盘子数每层减一，到 $n=0$ 时无事可做。以 $n=3$、`from = A`、`to = C`、`via = B` 为例，第一步搬的是最小的 1 号盘 `A → C`，最后一步同样是 1 号盘 `A → C`，共 $2^3-1=7$ 步。

#### 接口约定

`moves` 至少要有 $2^n-1$ 个单元；容量不足时返回 `false`，**此时 `moves` 与 `*count` 都不变**。成功时 `*count` 等于 $2^n-1$，记录按执行先后排列，`disk` 为盘子编号（$1$ 最小）。

#### 代码实现

```c
typedef struct
{
    int disk;
    char from;
    char to;
} HanoiMove;

static void hanoi_record(int n, char from, char to, char via, HanoiMove *moves, size_t *count)
{
    if (n == 0)
    {
        return;
    }
    hanoi_record(n - 1, from, via, to, moves, count);
    moves[(*count)++] = (HanoiMove){.disk = n, .from = from, .to = to};
    hanoi_record(n - 1, via, to, from, moves, count);
}

bool hanoi(int n, char from, char to, char via, HanoiMove *moves, size_t capacity, size_t *count)
{
    size_t required = 0;
    for (int i = 0; i < n; ++i)
    {
        if (required > capacity / 2)
        {
            return false;
        }
        required = required * 2 + 1;
    }
    if (required > capacity)
    {
        return false;
    }
    *count = 0;
    hanoi_record(n, from, to, via, moves, count);
    return true;
}
```

#### 复杂度分析

移动次数是 $2^n-1$，时间 $O(2^n)$；递归深度为 $n$，辅助空间 $O(n)$。注意这里指数级的代价来自「必须把每一步都记下来」，而移动序列本身就是 $2^n-1$ 长。

## 思考题

**题一：进栈顺序固定，哪些出栈顺序可能出现？** `1、2、3` 必须按这个顺序进同一个栈，但可以边进边出。`2、1、3` 和 `3、1、2` 哪个能作为出栈顺序？

**思路。** 想先输出 `2`，就进 `1`、进 `2`、出 `2`；这时 `1` 恰好在顶上，可以出 `1`，最后进出 `3`。若想先输出 `3`，则三者必须全部进栈，弹出 `3` 后顶上必定是 `2`，不能越过它取 `1`。对一般的候选序列，可以模拟进栈直到目标值来到栈顶，然后弹出；若输入已用尽且栈顶仍不匹配，就不可能。假定输入元素互异，长度为 $n$，每个元素最多进出一次，时间 $O(n)$，辅助空间 $O(n)$。

**约定与代码。** `in` 与 `out` 各有 `count` 个互异元素，`0 <= count <= SEQ_CAPACITY`；函数不修改两个数组。

```c
bool stack_permutation(const int *in, const int *out, int count)
{
    SeqStack stack;
    seq_init(&stack);
    int next = 0;
    for (int i = 0; i < count; ++i)
    {
        int top_value = 0;
        while (next < count && !(seq_peek(&stack, &top_value) && top_value == out[i]))
        {
            seq_push(&stack, in[next++]);
        }
        if (!seq_peek(&stack, &top_value) || top_value != out[i] || !seq_pop(&stack, &top_value))
        {
            return false;
        }
    }
    return next == count;
}
```

**题二：`front == rear` 到底说明什么？** 数组有 5 格。队列最初为空，接着连续尝试入队五次，不出队。分别按「留一格」和「记录长度」推演，第五次会发生什么？

**思路。** 留一格时，前四次成功，第五次会使写入位置追上队头，因此必须拒绝。记录长度时可以写满五格；此时算出来的下一写入下标恰好绕回 `front`，但 `length == 5`，不能再写。空队时下一写入下标也等于 `front`，区别在于 `length == 0`。**判断式属于具体表示，不是“循环队列”这四个字自带的公式。** 两种表示都只需 $O(1)$ 时间与 $O(1)$ 额外空间判断能否入队。

**约定与代码。** 两个谓词都接收当前下标（或长度）与容量，不依赖任何具体队列对象，因此可以套在任意容量的环上。

```c
bool can_enqueue_ring(int front, int rear, int capacity)
{
    return (rear + 1) % capacity != front;
}

bool can_enqueue_length(int length, int capacity)
{
    return length < capacity;
}
```

**题三：最长合法括号子串的长度。** 给定只含 `(` 与 `)` 的字符串，求其中最长的合法括号子串的长度。

**思路。** 只数「配对成功的括号对」不行：`()(()` 里配成了两对，最长合法子串却只有 2。换个角度，把「上一个没能配对的位置」留在栈里。栈底先放 `-1`，表示此前没有任何未配对的括号。读到 `(` 就把下标压栈；读到 `)` 就先弹栈——若弹空了，说明这个 `)` 自己配不上，把它写成新的栈底；否则当前长度就是 `i` 减去新的栈顶下标。以 `)()())` 为例：下标 `0` 的 `)` 弹空后成为新栈底；下标 `2` 的 `)` 配掉下标 `1`，长度 `2 - 0 = 2`；下标 `4` 的 `)` 配掉下标 `3`，长度 `4 - 0 = 4`；下标 `5` 的 `)` 再次弹空，答案停在 `4`。时间 $O(n)$，辅助空间 $O(n)$。

**约定与代码。** 输入须以 `\0` 结尾，长度不超过 `BRACKET_CAPACITY - 1`；返回最长合法子串的长度，空串返回 `0`。

```c
int longest_valid_brackets(const char *text)
{
    int stack[BRACKET_CAPACITY];
    int top = 0;
    int best = 0;
    stack[0] = -1;
    for (int i = 0; text[i] != '\0'; ++i)
    {
        if (text[i] == '(')
        {
            stack[++top] = i;
        }
        else if (text[i] == ')')
        {
            --top;
            if (top < 0)
            {
                top = 0;
                stack[0] = i;
            }
            else
            {
                int length = i - stack[top];
                if (length > best)
                {
                    best = length;
                }
            }
        }
    }
    return best;
}
```

**题四：让取最小值也是 $O(1)$。** 设计一个栈，支持进栈、出栈、取栈顶，并在 $O(1)$ 时间内取出当前栈内的最小值。

**思路。** 单个栈做不到：弹出最小值之后，剩余元素里的最小值无从得知。办法是再开一个「最小值栈」，只记录「到目前为止出现过的最小值」。进栈时，只有新值**小于等于**当前最小值才压入最小值栈——等于也要压，否则弹出后最小值会丢；出栈时，若弹出的值恰好等于最小值栈顶，就把它也弹掉。两个栈始终同步，最小值栈的栈顶就是当前最小值。四个操作都是 $O(1)$，辅助空间是元素个数的一倍。

**约定与代码。** 元素总数不超过 `SEQ_CAPACITY`，因此最小值栈的入栈不会失败（它的元素数不会超过值栈）。空栈时出栈、取栈顶、取最小值都返回 `false`，且不写输出参数。

```c
typedef struct
{
    SeqStack values;
    SeqStack mins;
} MinStack;

void minstack_init(MinStack *stack)
{
    seq_init(&stack->values);
    seq_init(&stack->mins);
}

bool minstack_empty(const MinStack *stack)
{
    return seq_empty(&stack->values);
}

bool minstack_push(MinStack *stack, int value)
{
    int current_min = 0;
    if (!seq_push(&stack->values, value))
    {
        return false;
    }
    if (!seq_peek(&stack->mins, &current_min) || value <= current_min)
    {
        return seq_push(&stack->mins, value);
    }
    return true;
}

bool minstack_pop(MinStack *stack, int *out)
{
    int current_min = 0;
    if (!seq_pop(&stack->values, out))
    {
        return false;
    }
    if (seq_peek(&stack->mins, &current_min) && current_min == *out)
    {
        seq_pop(&stack->mins, &current_min);
    }
    return true;
}

bool minstack_top(const MinStack *stack, int *out)
{
    return seq_peek(&stack->values, out);
}

bool minstack_min(const MinStack *stack, int *out)
{
    return seq_peek(&stack->mins, out);
}
```

**题五：滑动窗口最大值。** 给定数组与窗口长度 `window`，窗口从左向右每次右移一格，输出每个窗口内的最大值。

**思路。** 暴力做法对每个窗口扫一遍，耗时 $O(n\cdot window)$。关键观察是：若队列中的旧值不大于新值，旧值就可以淘汰，因为新值至少一样大、又更晚离开窗口。于是用双端队列**存下标**，队列中的值从队头到队尾**严格递减**。

每轮先从队头弹出滑出窗口的下标，再从队尾弹出值不大于新值的下标，最后让新下标入队。以 `[1, 3, -1, -3, 5]`、窗口 $3$ 为例：处理到 `5` 时，过期的 `3` 从队头离开，`-3` 和 `-1` 依次从队尾弹出，`5` 入队后成为队头。若窗口大小恰好等于队列容量，递减输入会填满队列；若先入队再清理，新的下标就可能根本没存进去。先清过期下标才能给新下标留出位置。

窗口满后，队头的值就是当前最大值。每个下标至多入队、出队一次，时间 $O(n)$，队列同时占用 $O(window)$ 个槽；本实现预留 `DEQUE_CAPACITY` 个槽。

**约定与代码。** 要求 `1 <= window <= count` 且 `window <= DEQUE_CAPACITY`（入队前至多保留 `window - 1` 个下标，因此入队不会失败）。`values` 提供 `count` 个元素，`out` 至少要有 `count - window + 1` 个单元，两数组不得重叠。返回写入的窗口个数，窗口长度不合法时返回 `-1` 且不写 `out`。

```c
int sliding_window_max(const int *values, int count, int window, int *out)
{
    if (window <= 0 || window > count || window > DEQUE_CAPACITY)
    {
        return -1;
    }
    Deque deque;
    deque_init(&deque);
    int written = 0;
    for (int i = 0; i < count; ++i)
    {
        int index = 0;
        while (deque_front(&deque, &index) && index <= i - window)
        {
            deque_pop_front(&deque, &index);
        }
        while (deque_back(&deque, &index) && values[index] <= values[i])
        {
            deque_pop_back(&deque, &index);
        }
        deque_push_back(&deque, i);
        if (i >= window - 1)
        {
            deque_front(&deque, &index);
            out[written++] = values[index];
        }
    }
    return written;
}
```
