# 线性表

给定一串数据，我们常常不只想知道「有哪些值」，还要知道「谁排在谁前面」。成绩录入表里，同一个分数可以出现两次；删掉第二次出现的分数，并不会删掉第一次。这样的操作依赖的是元素所在的**位置**，而不只是元素的值。

同一个次序可以有不同的存法。可以把元素在内存中挨着摆放，也可以把元素分开存放，再为每个元素记下它后面是谁。本章先约定怎样描述线性表，再分别考察这两种存法。比较操作代价时，始终问两个问题：**怎样找到要操作的位置？找到之后要做多少工作？**

## 考点速查

本节供复习与自测：初读时可以先跳过，学完全章后再回来核对。表中每一格的依据都在后文对应小节。

### 各存储结构的操作代价

| 操作 | 顺序表 | 单链表（不缓存长度与尾指针） | 单向循环链表（存尾指针） | 双向循环链表 | 静态链表 |
| --- | --- | --- | --- | --- | --- |
| 求表长 | $O(1)$ | $O(n)$ | $O(n)$ | $O(n)$ | $O(1)$（缓存了长度） |
| 按下标取元素 | $O(1)$ | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ |
| 按值查找（无序） | 最坏 $O(n)$ | 最坏 $O(n)$ | 最坏 $O(n)$ | 最坏 $O(n)$ | 最坏 $O(n)$ |
| 按值查找（有序） | 折半 $O(\log n)$ | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ |
| 取首元素 | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ |
| 取尾元素 | $O(1)$ | $O(n)$ | $O(1)$ | $O(1)$ | $O(n)$ |
| 已知前驱的插入、删除 | 仍要搬移，最坏 $O(n)$ | $O(1)$ | $O(1)$ | $O(1)$ | $O(1)$ |
| 按下标插入、删除 | 定位 $O(1)$，搬移最坏 $O(n)$ | 定位 $O(n)$，改链 $O(1)$ | 定位 $O(n)$，改链 $O(1)$ | 定位 $O(n)$，改链 $O(1)$ | 定位 $O(n)$，改游标 $O(1)$ |
| 已知结点地址删除 | — | 找前驱最坏 $O(n)$ | 找前驱最坏 $O(n)$ | $O(1)$ | 找前驱最坏 $O(n)$ |
| 尾插 | 未满时 $O(1)$ | $O(n)$ | $O(1)$ | $O(1)$ | 先找尾 $O(n)$ |
| 空间特征 | 连续空间，有空闲容量 | 按需分配，每结点一个链接 | 同单链表 | 每结点两个链接 | 固定数组，另需空闲链 |

### 十条结论

1. 线性表是同一类型元素组成的有限序列，逻辑上只有「直接后继」一种关系；存储方式与次序无关。位序从 $1$ 起，代码下标从 $0$ 起，`length` 是元素个数，最后一个有效下标是 `length - 1`。
2. 顺序表随机存取：$\operatorname{Loc}(a_i)=\operatorname{Loc}(a_1)+(i-1)c$，按下标取值 $O(1)$。
3. 顺序表插入、删除的开销全在搬移：各位置等可能时，平均搬移 $n/2$ 项（插入）与 $(n-1)/2$ 项（删除）。
4. 头结点有三个作用：让表首插入与中间插入都改成前驱的 `next`；让空表与非空表走同一条代码路径；让删除首元结点不必改头指针。它不属于逻辑序列，不计入表长。
5. 「单链表插入是 $O(1)$」只在**前驱已知**时成立；按下标、按值、按结点地址找前驱都可能是 $O(n)$。
6. 双向链表多存的 `prev` 只解决「已知结点找前驱」，按值查找与按下标查找仍是 $O(n)$。
7. 循环链表存尾指针最划算：取首、取尾、尾插、串联两表都是 $O(1)$；判空看尾指针是否就是头结点。
8. 静态链表用游标代替指针，插入、删除仍是 $O(1)$；但它和有序单链表一样不能常数时间取到逻辑中点，因此**不能折半查找**。
9. 存储密度是载荷与结点占用量之比：顺序表的单元密度为 $1$ 但有空闲容量，链式结点的密度小于 $1$ 但按需分配。
10. 就地处理的两条口诀：需要倒着访问时，先把后半段反转；需要一趟扫描完成时，用快慢指针或双指针。

## 逻辑结构：顺序与存放位置无关

**线性表**是由同一类型的元素组成的有限序列，记作 $L=(a_1,a_2,\ldots,a_n)$，$n$ 称为**表长**。例如，在 $(4,4,7)$ 中，第一个 $4$ 的直接后继是第二个 $4$；第二个 $4$ 的直接后继是 $7$。两个 $4$ 虽然值相等，仍是两个不同的元素实例。

| 看的是哪一层 | 要回答的问题 | 以 $(4,4,7)$ 为例 |
| --- | --- | --- |
| 逻辑结构 | 元素之间怎样排序？ | 第二个 $4$ 紧跟在第一个 $4$ 后面。 |
| 存储结构 | 元素和关系怎样存入内存？ | 可以挨着存三个值，也可以用链接把三个结点接起来。 |

用二元组 $(D,R)$ 描述时，$D$ 是表中各元素实例的集合，$R$ 记录**直接后继关系**：$R=\{\langle a_i,a_{i+1}\rangle\mid 1\le i<n\}$。这个关系只记录相邻两项。对非空表，首元素没有直接前驱，尾元素没有直接后继；不处在首尾的位置各有一个直接前驱和一个直接后继。若表只有一项，它既是首元素也是尾元素，因而两者都没有。若 $n=0$，则称为**空表**，$D$ 和 $R$ 都为空。

### 位序、下标与结点

**位序**是元素在逻辑顺序中的编号，从 $1$ 开始；本章 C 接口的**下标**从 $0$ 开始。对于 $(4,4,7)$，$7$ 的位序是 $3$、下标是 `2`；一般地，$a_i$ 的下标为 `i - 1`。无论底层怎样存放，按下标访问都指访问逻辑顺序中的这一项。

**结点**则是链式结构中的存储单元，里面有数据和链接。两个结点都可以存 `4`，但因为它们是不同的存储单元，结点地址不同。后面按值查找和按结点操作时，会用到这个区别。

### 本章的通用接口约定

示例用 `int` 存储数据，也用它表示表长。除特别说明外，传入的表和输出对象须有效；输出对象不得与表的存储重叠。各节另行约定可以传入 `NULL` 的情形、修改失败时的状态以及结点的释放责任。

## 顺序表：用地址计算定位

如果经常需要读「第几项」，最直接的存法是把元素按逻辑顺序摆进连续的内存单元。这种实现称为**顺序表**。例如，每个元素占 $4$ 字节、首项从地址 $100$ 开始时，第三项就从 $108$ 开始，不必先访问前两项。一般地，若每项占 $c$ 字节，则

$$
\operatorname{Loc}(a_i)=\operatorname{Loc}(a_1)+(i-1)c.
$$

按给定下标直接算出位置、在 $O(1)$ 时间内取值，称为**随机存取**。反过来，如果只知道值是 `7`，地址公式并不能告诉我们它排第几。无序时可以从表首逐项比较；如果有序，则可以利用排序关系做折半查找，每次根据中间项的值排除一侧。

### 算法思想：维护有效区间

例程在表对象中内嵌一个定长数组。数组的**容量**是能放多少项，表的**长度**是当前有多少有效项。例如，若 `length` 是 `3`，只有下标 `0`、`1`、`2` 有效，即使 `data[3]` 中碰巧有旧值，它也不是表的元素。初始化只需把有效区间缩成空区间；建表则把输入依次复制到数组开头，再记录新长度。

取值只访问给定下标；按值查找则从表首向后比较。例如，在 `[4, 4, 7]` 中查找 `4`，第一次比较就成功，返回的是 `0`，不是 `1`。

### 算法思想：插入向后让位，删除向前补位

插入不是覆盖旧项，而是选一个**间隙**，让它右侧的元素腾出一个位置。向 `[A, B, C, D]` 的下标 `1` 插入 `X` 时，新槽位在下标 `4`，但 `X` 应写在 `1`。

如果从前向后搬，第一步把 `B` 从下标 `1` 复制到 `2`，旧的 `C` 就被覆盖了；第二步再从下标 `2` 取值，读到的已经是 `B`。正确做法是先把 `D` 搬到 `4`，腾出 `3`；再把 `C` 搬到 `3`，腾出 `2`；最后把 `B` 搬到 `2`，才能把 `X` 写到 `1`。

![顺序表下标 1 插入 X：从 D 开始向右搬移后缀](images/array-insert.svg)

删除的空位在另一侧。例如，从 `[A, B, C, D]` 删除下标 `1` 后，先把 `C` 搬到 `1`，再把 `D` 搬到 `2`。这次每一步都从右边取值，因此应该**从前向后**搬。原下标 `3` 退出有效区间，不必擦除其中的旧值。

### 接口约定

`0 <= length <= SEQ_CAPACITY` 是表必须保持的不变量；有效区间是 `data[0..length)`，`length` 不是最后一个有效下标。

| 接口 | 参数与结果 |
| --- | --- |
| `seq_init`、`seq_length` | 初始化调用者提供的表，不清零数组；查询长度时直接返回有效项数。 |
| `seq_build` | 从不与表重叠的输入数组复制 `count` 项。`count` 为 `0` 时输入可为 `NULL`，合法正数时输入须有相应数量的可读项。`count` 超出 `[0, SEQ_CAPACITY]` 时失败。 |
| `seq_get`、`seq_delete_at` | 选择已有元素，要求 `0 <= index < length`。取值成功才写输出。 |
| `seq_find_first` | 返回第一次匹配的下标；未找到时返回 `-1`。 |
| `seq_insert_at` | 选择间隙，要求 `0 <= index <= length` 且表未满。空表只有下标 `0` 这一处间隙，非空表还可以选尾后间隙 `length`。 |

凡返回 `false`，都不改变表或输出值。建表函数只复制现成的值；若数据来自输入流，由调用者处理结束条件和读取错误。

### 代码实现

```c
#include <stdbool.h>
#include <stdlib.h>

#define SEQ_CAPACITY 1024

typedef struct
{
    int data[SEQ_CAPACITY];
    int length;
} SeqList;

void seq_init(SeqList *list)
{
    list->length = 0;
}

bool seq_build(SeqList *list, const int *values, int count)
{
    if (count < 0 || count > SEQ_CAPACITY)
    {
        return false;
    }
    for (int i = 0; i < count; ++i)
    {
        list->data[i] = values[i];
    }
    list->length = count;
    return true;
}

int seq_length(const SeqList *list)
{
    return list->length;
}

bool seq_get(const SeqList *list, int index, int *value)
{
    if (index < 0 || index >= list->length)
    {
        return false;
    }
    *value = list->data[index];
    return true;
}

int seq_find_first(const SeqList *list, int value)
{
    for (int i = 0; i < list->length; ++i)
    {
        if (list->data[i] == value)
        {
            return i;
        }
    }
    return -1;
}

bool seq_insert_at(SeqList *list, int index, int value)
{
    if (index < 0 || index > list->length || list->length == SEQ_CAPACITY)
    {
        return false;
    }
    for (int i = list->length; i > index; --i)
    {
        list->data[i] = list->data[i - 1];
    }
    list->data[index] = value;
    ++list->length;
    return true;
}

bool seq_delete_at(SeqList *list, int index)
{
    if (index < 0 || index >= list->length)
    {
        return false;
    }
    --list->length;
    for (int i = index; i < list->length; ++i)
    {
        list->data[i] = list->data[i + 1];
    }
    return true;
}
```

### 复杂度分析

建表复制 $n$ 项，耗时 $O(n)$。求长和按下标取值（含检查）耗时 $O(1)$，按值查找在只剩最后一项匹配或没有匹配时扫描全表，最坏 $O(n)$。

长度为 $n$ 时，插入移动 $n-\text{index}$ 项，删除移动 $n-1-\text{index}$ 项。若各个合法位置等可能，插入的移动次数从 $n$ 到 $0$，平均为 $n/2$；非空表删除的移动次数从 $n-1$ 到 $0$，平均为 $(n-1)/2$。**定位本身是常数时间，可能花线性时间的是搬移。** 未满时尾插不搬移，耗时 $O(1)$。

固定容量过大时会有闲置槽位，过小时则不能继续插入。动态数组可以换用更大的一段连续空间，但触发扩容的那一次追加还要算上复制旧元素的成本。

## 单链表：用链接表达顺序

顺序表插入时不能把后缀留在原地，因为地址位置本身就决定了次序。如果希望让已有元素留在原处，只改「谁接在谁后面」，可以把数据分别放入结点，再通过链接表达顺序。单链表的每个结点有一个 `next`，指向它的下一个结点；结点无须连续存放，普通线性链的最后一个 `next` 为 `NULL`。

### 为什么需要头结点

先看不设头结点的链 `first → 4 → 7 → NULL`。要把 `5` 插在 `4` 和 `7` 之间，可以让新结点指向 `7`，再把 `4` 的 `next` 改成指向 `5`。现在要把 `2` 插在 `4` 前面：让新结点指向 `4` 仍然可行，但这一次没有前一个结点的 `next` 可改，必须改的是头指针变量 `first`。空表中 `first` 是 `NULL`，插入第一项也必须改它。也就是说，无头结点时，表首插入和中间插入修改的不是同一种链接。

在首数据结点前放一个不携带有效数据的**头结点**（`sentinel`），就能让首数据结点也有一个物理前驱。现在两种插入都能写成：「让新结点接上前驱原来的后继，再让前驱指向新结点」。插在表首时，前驱只不过恰好是 `sentinel`。这个辅助结点不属于逻辑序列，不计入表长。首数据结点也称为**开始结点**，不要与头结点混淆。

| 表示 | 非空表从哪里找到首数据结点？ | 空表 | 插入表首时改哪里？ |
| --- | --- | --- | --- |
| 无头结点 | 头指针 `first` 直接指向它 | `first == NULL` | 改 `first` |
| 有头结点 | 头指针指向 `sentinel`，沿 `sentinel->next` 找到它 | `sentinel->next == NULL` | 改前驱的 `next`，此处前驱是 `sentinel` |

### 建表与清理

#### 算法思想

给定输入 `[4, 7, 9]`，每读一项就可以组织进链里。把新项放在表首，不用去找尾部；若要保留输入顺序，就把新项放在表尾，并记住当前的尾结点。

| 方法 | 每读一项怎样接链？ | 依次读入 `4`、`7`、`9` 后的链 |
| --- | --- | --- |
| 头插 | 新结点指向原来的首项，新结点成为首项 | `4`；`7 → 4`；`9 → 7 → 4` |
| 尾插 | 当前尾结点接上新结点，尾指针移到新结点 | `4`；`4 → 7`；`4 → 7 → 9` |

无头结点时，若直接用 `first` 和 `tail` 尾插，第一次必须写 `first`，后续才写 `tail->next`。下面让 `tail` 一开始指向临时头结点，第一次和以后都只写 `tail->next`。函数完成时交付的是数据链，并不会把临时头结点交出去。

清理时不能先释放当前结点再读取它的 `next`。先保存后继，再释放当前结点，就能沿链逐个回收。

#### 接口约定与所有权

调用者提供首链接，且建表前该链接必须为空。例如，无头结点时声明 `ListNode *first = NULL;`，传 `&first`；有头结点时声明 `ListNode sentinel = {0};`，传 `&sentinel.next`。`count == 0` 时 `values` 可以为 `NULL`；`count > 0` 时须提供 `count` 个可读的值。

建表成功后，首链接拥有所有新分配的数据结点。`count` 为负或分配失败时返回 `false`；已申请的部分全部回收，输出链接保持不变。`list_clear` 释放所传链接拥有的整条无环链，并将链接置空，但不释放链接所在的对象（如头结点）。此前借用的数据结点指针不能再用来访问这些已释放的结点。

#### 代码实现

```c
typedef struct ListNode
{
    int value;
    struct ListNode *next;
} ListNode;

static ListNode *list_node_create(int value, ListNode *next)
{
    ListNode *node = malloc(sizeof *node);
    if (node != NULL)
    {
        *node = (ListNode){.value = value, .next = next};
    }
    return node;
}

void list_clear(ListNode **first)
{
    ListNode *node = *first;
    while (node != NULL)
    {
        ListNode *next = node->next;
        free(node);
        node = next;
    }
    *first = NULL;
}

bool list_build_front(ListNode **first, const int *values, int count)
{
    if (count < 0)
    {
        return false;
    }
    ListNode *head = NULL;
    for (int i = 0; i < count; ++i)
    {
        ListNode *node = list_node_create(values[i], head);
        if (node == NULL)
        {
            list_clear(&head);
            return false;
        }
        head = node;
    }
    *first = head;
    return true;
}

bool list_build_back(ListNode **first, const int *values, int count)
{
    if (count < 0)
    {
        return false;
    }
    ListNode sentinel = {0};
    ListNode *tail = &sentinel;
    for (int i = 0; i < count; ++i)
    {
        tail->next = list_node_create(values[i], NULL);
        if (tail->next == NULL)
        {
            list_clear(&sentinel.next);
            return false;
        }
        tail = tail->next;
    }
    *first = sentinel.next;
    return true;
}
```

#### 复杂度分析

两种方法每读一个值都只接一次链，建表耗时 $O(n)$；不计新建的数据结点，只用 $O(1)$ 辅助空间。清理逐项释放，耗时 $O(n)$。

### 查找、插入和删除

#### 算法思想：先找前驱，再改链接

顺序表能用下标算地址。单链表不能这样定位：从头结点出发，要沿 `next` 一个个走。按下标定位时，走到目标的**前驱**就够了：它的 `next` 给出目标。按结点地址定位前驱时，同样逐个检查 `prev->next` 是否指向目标。按值查找则读取沿途结点的值；例如 `4 → 4 → 7` 中，按值查找 `4` 会返回第一个 `4`，而以第二个 `4` 的地址查找其前驱，会找到第一个 `4`。

看链 `sentinel → 4 → 7 → 9`。已知 `4` 是前驱，要插入 `5`，只需先让 `5` 指向 `7`，再让 `4` 指向 `5`。删除 `7` 时，只需让它的前驱绕过它、直接指向 `9`，然后释放 `7`。这两种修改都不必挪动其他结点。

若只给了 `7` 的地址，情况就不同了：`7->next` 能找到 `9`，却不能倒着找到 `4`。**知道目标，不等于知道前驱。** 在目标前插必须先找到它的前驱，再转为后插。先在目标后插、再交换数据并不等价：这样原先指向 `7` 的指针仍指向原结点，但该结点里已不是原来的数据。

按下标插入时，只需要找到间隙之前那个结点。在 `4 → 7 → 9` 中，下标 `3` 的前驱是 `9`，所以仍能插入；但它已经没有后继，不能删除下标 `3` 的元素。有序插入也通过找前驱完成：在 `2 → 4 → 4 → 7` 中插入 `4`，越过两个原有的 `4` 再接链。

#### 接口约定、错误处理与所有权

本节使用带头结点的无环单链表。`list_length` 只数数据结点；查询成功返回可修改的**借用指针**，即允许通过指针访问或修改活着的结点，但不交付其所有权。

| 接口 | 传入条件与结果 |
| --- | --- |
| `list_at`、`list_find_first` | 分别按下标取结点、按值返回第一个匹配结点，失败返回 `NULL`。 |
| `list_insert_after` | 调用者已经定位到有效前驱，可以是头结点。 |
| `list_insert_at`、`list_delete_at` | 插入接受 `0 <= index <= length`，删除接受 `0 <= index < length`，由函数定位前驱。 |
| `list_insert_before`、`list_delete_node` | 目标为 `NULL` 或仍存活的结点。按地址寻找；头结点和表外结点都不匹配。 |
| `list_insert_sorted` | 原表须按值非降序排列，新结点放在已有等值项之后。 |

因位置无效、目标不匹配或分配失败返回 `false` 时，表不变。新结点插入后归表所有；删除会释放指定结点，使指向它的借用指针失效，其他结点的地址不变。

#### 代码实现

```c
int list_length(const ListNode *sentinel)
{
    int length = 0;
    for (const ListNode *node = sentinel->next; node != NULL; node = node->next)
    {
        ++length;
    }
    return length;
}

static ListNode *list_predecessor_at(ListNode *sentinel, int index)
{
    if (index < 0)
    {
        return NULL;
    }
    ListNode *prev = sentinel;
    while (index > 0 && prev->next != NULL)
    {
        prev = prev->next;
        --index;
    }
    return index == 0 ? prev : NULL;
}

static ListNode *list_predecessor_of(ListNode *sentinel, const ListNode *target)
{
    ListNode *prev = sentinel;
    while (prev->next != NULL && prev->next != target)
    {
        prev = prev->next;
    }
    return prev->next != NULL ? prev : NULL;
}

ListNode *list_at(ListNode *sentinel, int index)
{
    ListNode *prev = list_predecessor_at(sentinel, index);
    return prev != NULL ? prev->next : NULL;
}

ListNode *list_find_first(ListNode *sentinel, int value)
{
    for (ListNode *node = sentinel->next; node != NULL; node = node->next)
    {
        if (node->value == value)
        {
            return node;
        }
    }
    return NULL;
}

bool list_insert_after(ListNode *prev, int value)
{
    ListNode *node = list_node_create(value, prev->next);
    if (node == NULL)
    {
        return false;
    }
    prev->next = node;
    return true;
}

bool list_insert_before(ListNode *sentinel, const ListNode *target, int value)
{
    ListNode *prev = list_predecessor_of(sentinel, target);
    return prev != NULL && list_insert_after(prev, value);
}

bool list_insert_at(ListNode *sentinel, int index, int value)
{
    ListNode *prev = list_predecessor_at(sentinel, index);
    return prev != NULL && list_insert_after(prev, value);
}

static bool list_delete_after(ListNode *prev)
{
    if (prev == NULL || prev->next == NULL)
    {
        return false;
    }
    ListNode *node = prev->next;
    prev->next = node->next;
    free(node);
    return true;
}

bool list_delete_node(ListNode *sentinel, const ListNode *target)
{
    return list_delete_after(list_predecessor_of(sentinel, target));
}

bool list_delete_at(ListNode *sentinel, int index)
{
    return list_delete_after(list_predecessor_at(sentinel, index));
}

bool list_insert_sorted(ListNode *sentinel, int value)
{
    ListNode *prev = sentinel;
    while (prev->next != NULL && prev->next->value <= value)
    {
        prev = prev->next;
    }
    return list_insert_after(prev, value);
}
```

#### 复杂度分析：找到位置和修改链接分开算

| 操作 | 定位代价 | 定位后的工作 |
| --- | --- | --- |
| 已知前驱，后插或摘除后继 | 不再扫描 | 只改单个前驱的链接并分配或释放一个结点，$O(1)$ |
| 按下标插入或删除 | 最坏沿链走到尾部，$O(n)$ | 改链接，$O(1)$ |
| 只知道目标地址，在它前面插入或删除它 | 最坏扫完整条链找前驱，$O(n)$ | 改链接，$O(1)$ |
| 有序插入 | 最坏扫到尾部找插入点，$O(n)$ | 改链接，$O(1)$ |

因此，「单链表插入是 $O(1)$」只有在**前驱已经可用**时成立。按下标或按值查找、按结点找前驱都可能走过整表。本节的单链表不缓存长度，求长本身也要遍历，耗时 $O(n)$；它也不缓存尾指针，因此单独追加还要找尾。尾插建表中，`tail` 一直可用，才可以每次用 $O(1)$ 时间追加。

### 就地稳定分区：非负数在前

#### 算法思想

若只要求非负数出现在负数之前，`0 → 3 → -5 → -2` 也是 `0 → -2 → -5 → 3` 的一种分区结果。但如果这些数来自按时间记录的数据，同组内部也可能需要维持原次序。要求每组内的相对顺序都不变，称为**稳定**；本例的稳定结果只能是 `0 → 3 → -2 → -5`。

把已经见到的负数另接成一条临时链，按读到的顺序尾插；遇到非负数则留在原处。让 `prev` 指向已处理的非负前缀末端；这个前缀为空时，`prev` 指向头结点。下一项永远是 `prev->next`。遇到负数要摘下它，但 `prev` 不前移，否则可能跳过刚刚接回来的后继。

以 `0 → -2 → -5 → 3` 为例：

| 当前检查项 | 操作 | 主链 | 临时负数链 |
| --- | --- | --- | --- |
| `0` | 保留，`prev` 移到 `0` | `0 → -2 → -5 → 3` | 空 |
| `-2` | 从 `0` 后摘下并尾插；`prev` 留在 `0` | `0 → -5 → 3` | `-2` |
| `-5` | 再从 `0` 后摘下并尾插；`prev` 仍在 `0` | `0 → 3` | `-2 → -5` |
| `3` | 保留，`prev` 移到 `3` | `0 → 3` | `-2 → -5` |

![稳定分区的中间状态：已摘下 −2，下一步摘 −5](images/stable-partition.svg)

图中的实线是摘下 `-2` 后的现有链接；虚线是接下来要写的链接：`0` 越过 `-5` 接到 `3`，负数链的尾结点 `-2` 接到 `-5`。扫描结束后，`prev` 指向 `3`，把临时负数链接在它后面即可。

#### 接口约定与边界

输入为带头结点的无环单链表。函数只重接已有的数据结点，不分配、不释放、不交换数据；原头结点和已有结点的地址、载荷与所有权不变，借用指针仍指向原结点。全负时 `prev` 一直在头结点，最后将负数链接回表首；全非负时负数链为空，末尾仍接 `NULL`；空表也不需要特判。

#### 代码实现

```c
void list_partition_nonnegative_first(ListNode *sentinel)
{
    ListNode negative_sentinel = {0};
    ListNode *negative_tail = &negative_sentinel;
    ListNode *prev = sentinel;
    while (prev->next != NULL)
    {
        ListNode *node = prev->next;
        if (node->value >= 0)
        {
            prev = node;
        }
        else
        {
            prev->next = node->next;
            node->next = NULL;
            negative_tail->next = node;
            negative_tail = node;
        }
    }
    prev->next = negative_sentinel.next;
}
```

#### 复杂度分析

每轮恰好处理一个结点，时间 $O(n)$，辅助空间 $O(1)$。临时头结点在栈上，只用它的 `next` 找负数链的首项；最终没有任何链接指向该临时对象。

## 循环链表：改变结束条件

普通线性链走到尾部就结束。若任务需要反复访问一串对象，或者希望从尾部快速回到首项，可以把尾部接回入口。这种实现称为**循环链表**。变成环的是存储链接，逻辑上仍可用头结点标出首尾的分界。

![带头结点的单向循环和双向循环，两种环各含两个数据结点](images/rings.svg)

图中两种环都有两个数据结点。单向环沿 `next` 绕一圈，尾结点的后继就是头结点；双向环还可以反着走，头结点沿 `prev` 能直接找到末项。

### 单向循环链表

#### 算法思想：用一个尾指针找首尾

在带头结点的单向环中，末项的 `next` 指回头结点；空表让头结点指向自己。从环中任一结点沿 `next` 都能访问整个表。若要按表的逻辑顺序访问数据，就从首数据结点出发，遇到头结点时结束，而不是等待 `NULL`。

只保存头指针时，顺着它的 `next` 就能找到首项，但仍得走一圈才能认出尾项。若改为保存 `tail`，尾项已知，沿 `tail->next` 能找到头结点，再走一步就到首项。空表时约定 `tail` 就是头结点，这时不能把它当成数据。

#### 算法思想：串联与清理

例如，目标环存 `1 → 2`，源环存 `7 → 8`。先记住目标头结点；让 `2` 指向 `7`，再让 `8` 指回目标头结点，最后把目标的 `tail` 更新为 `8`。源头结点不参与结果，重置为指向自身即可。如果目标为空，它的 `tail` 正好是头结点，改的是同一个 `tail->next`。如果源为空，则无须改链接。

清理时，先把末项指向头结点的链接改为 `NULL`，就可复用线性链的释放方法，最后把头结点恢复为空环。

#### 接口约定与所有权

表对象和头结点由调用者提供。两个表不得共用头结点，使用期间头结点地址必须保持不变。`circular_list_init` 用于尚不拥有数据结点的对象；`circular_list_clear` 释放数据结点，保留可复用的空环。

`circular_list_append` 要求两表互不相交，结果次序为「目标在前、来源在后」。源数据结点的所有权转给目标，源恢复为空环；两个头结点都不释放，存活数据结点的地址不变。`circular_list_push_back` 分配失败时返回 `false`，表不变。

#### 代码实现

```c
typedef struct
{
    ListNode *tail;
} CircularList;

void circular_list_init(CircularList *list, ListNode *sentinel)
{
    sentinel->next = sentinel;
    list->tail = sentinel;
}

bool circular_list_push_back(CircularList *list, int value)
{
    if (!list_insert_after(list->tail, value))
    {
        return false;
    }
    list->tail = list->tail->next;
    return true;
}

void circular_list_append(CircularList *dest, CircularList *source)
{
    ListNode *source_sentinel = source->tail->next;
    if (source->tail == source_sentinel)
    {
        return;
    }
    ListNode *dest_sentinel = dest->tail->next;
    dest->tail->next = source_sentinel->next;
    source->tail->next = dest_sentinel;
    dest->tail = source->tail;
    circular_list_init(source, source_sentinel);
}

void circular_list_clear(CircularList *list)
{
    ListNode *sentinel = list->tail->next;
    if (list->tail != sentinel)
    {
        list->tail->next = NULL;
        list_clear(&sentinel->next);
    }
    circular_list_init(list, sentinel);
}
```

#### 复杂度分析

只存头指针时，取首 $O(1)$，取尾 $O(n)$；串联两表通常要分别遍历到尾部，定位花 $O(n+m)$（空表以头结点为尾）。保存尾指针时，取首、取尾都为 $O(1)$，串联和尾插也不需要扫描，均为 $O(1)$。清理仍要释放每个数据结点，耗时 $O(n)$。

### 双向循环链表

#### 算法思想：让结点也能找到前驱

在单链表中，即使拿到了目标地址，也不一定知道该改哪个前驱。如果需要频繁删除已知结点，可以在每个结点中另存一个 `prev`，让它直接指向前驱。这就是**双向链表**；把首尾通过头结点接成环，就是带头结点的双向循环链表。

在双向环中，沿任一方向走一步再往回走，应当回到原结点。即对环中任意 `node`，都有 `node->prev->next == node` 和 `node->next->prev == node`。因此插入时，新结点先分别指向左右邻居，两位邻居再反过来指向它；删除时，让两位邻居互相指向即可。

例如，把 `7` 插在 `4` 和 `9` 之间，令 `7` 的前驱为 `4`、后继为 `9`，再使 `4` 的后继和 `9` 的前驱都变成 `7`。若表里只有一个数据结点，那么删除时两位邻居其实是同一个头结点，写完两个方向就恢复为空环。

`sentinel->next` 和 `sentinel->prev` 分别给出首尾；空表时两个链接都回指头结点，没有数据结点可返回。

#### 接口约定与所有权

`dlist_init` 初始化调用者提供的头结点，要求没有尚待释放的数据结点。成环后头结点不能搬动。前插和后插要求提供环中已定位的结点，允许它是头结点；插入成功时新结点归环所有，分配失败不改变环。

`dlist_delete_node` 的目标必须是环中的数据结点，不能删除头结点。删除释放目标，其借用指针随之失效。`dlist_clear` 释放所有数据结点，保留头结点和可复用的空环。

#### 代码实现

```c
typedef struct DListNode
{
    int value;
    struct DListNode *prev;
    struct DListNode *next;
} DListNode;

void dlist_init(DListNode *sentinel)
{
    sentinel->prev = sentinel;
    sentinel->next = sentinel;
}

bool dlist_insert_after(DListNode *prev, int value)
{
    DListNode *node = malloc(sizeof *node);
    if (node == NULL)
    {
        return false;
    }
    DListNode *next = prev->next;
    *node = (DListNode){.value = value, .prev = prev, .next = next};
    next->prev = node;
    prev->next = node;
    return true;
}

bool dlist_insert_before(DListNode *next, int value)
{
    return dlist_insert_after(next->prev, value);
}

void dlist_delete_node(DListNode *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    free(node);
}

void dlist_clear(DListNode *sentinel)
{
    DListNode *node = sentinel->next;
    dlist_init(sentinel);
    while (node != sentinel)
    {
        DListNode *next = node->next;
        free(node);
        node = next;
    }
}
```

#### 复杂度分析

前插、后插、删除在**不含定位**时均为 $O(1)$。双向链接解决的是从已知结点找邻居的问题，不会让按位序或按值查找变成随机存取；这两种查找仍可能扫描全表。清理耗时 $O(n)$。双向环因此适合频繁摘除已知结点或频繁操作首尾，代价是每个结点多存一个指针。

## 怎样选择存储结构

先问调用者通常能给出什么位置线索。「经常插入」本身还不足以选择链表：若总是只给下标，单链表可能每次都得扫描；若调用者已经持有前驱，改链的代价才真正比搬移后缀低。

| 操作 | 本章顺序表 | 本章无长度缓存、无尾缓存的单链表 |
| --- | --- | --- |
| 取长度或按下标访问 | $O(1)$ | 求长 $O(n)$；按下标访问最坏 $O(n)$ |
| 无序按值查找 | 最坏 $O(n)$ | 最坏 $O(n)$ |
| 有序按值查找 | 可以折半，$O(\log n)$ | 不能直接访问逻辑中点，通常顺序扫描，最坏 $O(n)$ |
| 在任意下标插入或删除 | 定位 $O(1)$，搬移最坏 $O(n)$ | 找前驱最坏 $O(n)$，改链接 $O(1)$ |
| 已给出修改位置的插入或删除 | 已知下标仍可能要搬移 | 已知前驱时 $O(1)$ |
| 尾插 | 未满时 $O(1)$ | 含定位 $O(n)$，保存尾指针时 $O(1)$ |

例如，常按编号读取第 $i$ 项，或想对有序数据折半查找，优先考虑顺序表。元素个数已知、希望紧凑存放时，连续数组也合适。若数据逐步到来且不知道最大长度，链式存储可以按需分配和回收，不必为最大长度预留整块空间。若主要操作是反复摘除手中已有地址的结点，双向环比不记录前驱的单链表更适合。

**结点存储密度**是载荷占用量与结点占用量之比。纯载荷数组的有效单元只存数据，单元密度为 $1$；链式结点还要存链接，并可能有对齐填充，因此密度小于 $1$。不过，单元密度不是整个表的空间使用率。例如，容量为 $1024$ 的数组只存了 $3$ 项，虽然这 $3$ 个单元没有额外链接，仍有大量空间闲置。比较整个表还要计入空闲容量、头结点以及分配器开销等。

## 拓展：顺序表中的批量处理

### 删除所有指定值

#### 算法思想：一次填好所有空缺

在 `[1, 4, 4, 4, 7, 9]` 中删除所有 `4`，可以连续调用三次单项删除，但这样会反复搬 `7` 和 `9`。若把三个 `4` 留下的空缺当成一个区间，就只要搬后缀一次。

只要表有序，不管非降序还是非升序，等值项都连续。找到第一个匹配的下标 `first`，再沿这一段找到尾后下标 `end`。本例中 `first = 1`、`end = 4`，把 `[end, length)` 搬到从 `first` 开始的位置，最后减去 `end - first`。未命中时不搬移；若匹配段直达表尾，则 `end == length`，没有后缀需要搬。

无序表不能靠一段连续区间解决。例如，从 `[4, 1, 4, 7]` 删除 `4`，可以把 `1` 和 `7` 过滤到辅助数组，再复制回原表；也可以直接把保留项写回原表。在就地版本中，`read` 扫过每一项，`write` 指向下一项要写的位置：跳过下标 `0` 的 `4`，把 `1` 写到 `0`；再跳过下标 `2` 的 `4`，把 `7` 写到 `1`。因为 `write <= read`，写入不会覆盖尚未读过的值；因为按读取次序保留，结果保持原相对顺序。这种**就地压缩**也适用于有序表。

#### 接口约定

`seq_remove_all_sorted` 要求输入有序（两种排序方向均可）；`seq_remove_all` 不要求有序。两者直接更新原表的有效区间，不改未被删除元素的相对顺序。

#### 代码实现

```c
void seq_remove_all_sorted(SeqList *list, int value)
{
    int first = seq_find_first(list, value);
    if (first < 0)
    {
        return;
    }
    int end = first + 1;
    while (end < list->length && list->data[end] == value)
    {
        ++end;
    }
    int removed = end - first;
    for (int i = end; i < list->length; ++i)
    {
        list->data[i - removed] = list->data[i];
    }
    list->length -= removed;
}

void seq_remove_all(SeqList *list, int value)
{
    int write = 0;
    for (int read = 0; read < list->length; ++read)
    {
        if (list->data[read] != value)
        {
            if (write != read)
            {
                list->data[write] = list->data[read];
            }
            ++write;
        }
    }
    list->length = write;
}
```

#### 复杂度分析

逐个删除命中项最坏耗时 $O(n^2)$。两种批量实现含查找均最坏 $O(n)$，辅助空间 $O(1)$；过滤到辅助数组再复制回的做法时间、辅助空间均为 $O(n)$。有序版本也可以用适合排序方向的两次折半查找确定区间，但即使查找变快，后缀搬移仍可能花线性时间。

### 去重：每个值只留第一次

#### 算法思想：先辨认重复，再就地压缩

去重与批量删除的区别是事先不知道要删哪些值：扫描到一项时，若此前已经保留过同值元素，就跳过它。仍然让 `write` 记录已保留项数，只把要留下的项写入前缀。

| 输入 | 怎样判断当前值是否已保留？ | 示例 |
| --- | --- | --- |
| 有序表 | 同值项连续，只与保留前缀的最后一项比较。若前缀为空，直接保留。 | `[2, 2, 5, 5, 8]` 依次保留 `2`、`5`、`8`。 |
| 无序表 | 同值项可能被隔开，必须检查整个已保留前缀。 | 在 `[2, 5, 2, 8]` 中，读到第二个 `2` 时，最后保留的是 `5`，仍要跳过 `2`。 |

#### 接口约定

`seq_unique_sorted` 要求输入有序；`seq_unique` 不要求有序。两者都保留每个值的第一次出现，保持保留项原顺序，支持空表。

#### 代码实现

```c
void seq_unique_sorted(SeqList *list)
{
    int write = 0;
    for (int read = 0; read < list->length; ++read)
    {
        if (write == 0 || list->data[read] != list->data[write - 1])
        {
            if (write != read)
            {
                list->data[write] = list->data[read];
            }
            ++write;
        }
    }
    list->length = write;
}

void seq_unique(SeqList *list)
{
    int write = 0;
    for (int read = 0; read < list->length; ++read)
    {
        int value = list->data[read];
        int i = 0;
        while (i < write && list->data[i] != value)
        {
            ++i;
        }
        if (i == write)
        {
            if (write != read)
            {
                list->data[write] = value;
            }
            ++write;
        }
    }
    list->length = write;
}
```

#### 复杂度分析

两种实现均用 $O(1)$ 辅助空间。有序版每项只需一次判断，共 $O(n)$；无序版最坏要反复扫描不断变长的前缀，共 $O(n^2)$。若允许用散列表记录见过的值，可用 $O(n)$ 额外空间换取期望 $O(n)$ 时间。

### 顺序表分区：区分稳定与原地

#### 算法思想：先决定是否必须保持组内顺序

仍以 `[0, -2, -5, 3]` 为例。稳定版先统计非负项：共有两项，所以工作区下标 `0`、`1` 留给非负项，下标 `2`、`3` 留给负项。再从左到右读入 `0`、`-2`、`-5`、`3`，两组各自向后写，得到 `[0, 3, -2, -5]`，最后复制回原表。因为每组都按读入顺序写入，组内不会换序。

若不要求稳定，可以用 `left`、`right` 标出尚未确认的闭区间。左端跳过本来就正确的非负项，右端跳过本来就正确的负项。两端都停下且还没相遇，就找到了一对放错的项，交换后收窄区间。本例会交换 `-2` 和 `3`，得到 `[0, 3, -5, -2]`。它仍然是正确的分区结果，却交换了两个负数的相对次序。两下标相遇或交错时停止；只剩一项时，它无论属于哪组都已在两段之间，不必交换。

#### 接口约定

`seq_partition_nonnegative_first_stable` 要求调用者提供至少 `length` 个单元的可写工作区，工作区不得与表重叠，所有权不转移；空表可以传 `NULL`。`seq_partition_nonnegative_first` 不需要工作区，也不保证稳定。两个函数都不改变表长。

#### 代码实现

```c
void seq_partition_nonnegative_first_stable(SeqList *list, int *workspace)
{
    int nonnegative_count = 0;
    for (int i = 0; i < list->length; ++i)
    {
        if (list->data[i] >= 0)
        {
            ++nonnegative_count;
        }
    }
    int nonnegative = 0;
    for (int i = 0; i < list->length; ++i)
    {
        int value = list->data[i];
        if (value >= 0)
        {
            workspace[nonnegative++] = value;
        }
        else
        {
            workspace[nonnegative_count++] = value;
        }
    }
    for (int i = 0; i < list->length; ++i)
    {
        list->data[i] = workspace[i];
    }
}

void seq_partition_nonnegative_first(SeqList *list)
{
    int left = 0;
    int right = list->length - 1;
    while (left < right)
    {
        while (left < right && list->data[left] >= 0)
        {
            ++left;
        }
        while (left < right && list->data[right] < 0)
        {
            --right;
        }
        if (left < right)
        {
            int value = list->data[left];
            list->data[left++] = list->data[right];
            list->data[right--] = value;
        }
    }
}
```

#### 复杂度分析

| 本节实现 | 组内顺序 | 时间 | 辅助空间 |
| --- | --- | --- | --- |
| 先计数，再分类写入工作区并复制回来 | 稳定 | $O(n)$（含计数和复制） | $O(n)$ |
| 从两端寻找错位项并交换 | 不保证稳定 | $O(n)$（左右下标只向内走） | $O(1)$ |

## 拓展：用下标链接、用指针重组

### 静态链表

如果只能用一段预先分配的数组，不能为每个结点单独申请内存，或者不能存储机器指针，是否还能用「记下后继」来表达顺序？可以：后继不一定要用地址表示，只要能够唯一标识下一个结点，就能找到它。在数组里，槽位下标正好可以充当这个标识。

**静态链表**把结点放在同一数组中，每个结点保存数据域和后继下标。这个下标称为**游标**，作用相当于 `next`。例如，约定 `0` 号单元作头结点、游标值 `0` 表示到达链尾，数据只放在其余单元。若游标路径是 `0 → 3 → 1 → 0`，就先读槽 `3`，再读槽 `1`；最后一个 `0` 是结束标志，不能当成数据继续读。

#### 算法思想：在有效链与空闲槽之间转移

已知前驱在槽 `3`，要在它与槽 `1` 之间插入一项，可以先取空闲槽 `2`，令槽 `2` 的游标指向原后继 `1`，再让槽 `3` 指向 `2`。删除刚插入的项时，先让 `3` 直接指向 `1`，再回收槽 `2`。没有空闲槽时，插入失败，不能覆盖已有元素。

可以用游标 `-1` 标出空闲槽，每次线性扫描寻找；也可以把空闲槽单独组成一条空闲链，从链首取还，耗时 $O(1)$。注意，数组可以直接访问「槽 `1`」，却不能直接访问「逻辑下标 `1`」：后者仍需沿游标找到第二项。即使逻辑上有序，也不能只靠这种表示做折半查找。

### 判断链中是否存在环

如果一条本应在 `NULL` 处结束的链意外接回前面的结点，普通遍历就会反复经过同一段。要判断是否重复经过结点，可以保存所有访问过的地址；如果不想用随结点数增长的空间，可以比较两个步速不同的指针。

#### 算法思想：Floyd 快慢指针

两个指针从同一个首结点出发，每轮先让慢指针走一步、快指针走两步，再比较地址。不能在出发前比较，因为两指针起初当然相同。快指针到达 `NULL`，或者下一轮已不能走满两步，就说明链有终点，没有环。

例如 `1 → 2 → 3 → 4`，再让 `4` 接回 `2`。第一轮慢指针到 `2`、快指针到 `3`；第二轮分别到 `3`、`2`；第三轮都到 `4`，因此检测到环。一般地，两指针都进入环后，快指针每轮相对慢指针多走一步。若将距离按环长取模，每轮都向相遇推进一格，终会出现两者距离为零的一轮。

#### 接口约定

`list_has_cycle` 接收首数据结点指针（带头结点时传 `sentinel.next`），不修改链。空链无环，结点指向自身则有环。比较的是结点地址，不是载荷：不同结点都存 `4` 不构成环。如果存储结构本来就约定为循环链表，检测出环不代表结构错误。

#### 代码实现

```c
bool list_has_cycle(const ListNode *first)
{
    const ListNode *slow = first;
    const ListNode *fast = first;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast)
        {
            return true;
        }
    }
    return false;
}
```

#### 复杂度分析

设 $n$ 为可达的不同结点数。无环时快指针走到末尾就停止；有环时进环后至多再走环长那么多轮就会相遇。因此时间 $O(n)$，辅助空间 $O(1)$。

### 按原位序奇偶拆成两表

#### 算法思想

如果要把链表中交替出现的两路数据拆开，分组依据是原来排在第几位，而不是值的奇偶。例如，`8 → 7 → 6 → 5 → 4` 按位序拆成 `8 → 6 → 4` 和 `7 → 5`；第一条链里恰好都是偶数，但它们的**原位序**是 $1,3,5$。

让 `odd` 指向当前奇位结点。先从 `8` 后摘下 `7`，尾插到偶位表；主链此时仍从 `8` 接到 `6`，所以沿它走一步正好来到下一奇位。接下来从 `6` 后摘下 `5`。最后到了 `4`，没有后继可摘，就结束。由于偶位项按遇到的次序尾插，两条结果链都维持各自的原顺序。

#### 接口约定与所有权

调用者提供两个不同的头结点：原表无环，偶位表原本为空。过程不分配也不释放结点；被摘下的结点转归偶位表，地址不变。空表以及末尾只剩一个奇位结点时，不再执行摘取。

#### 代码实现

```c
void list_split_odd_even(ListNode *odd_sentinel, ListNode *even_sentinel)
{
    ListNode *even_tail = even_sentinel;
    ListNode *odd = odd_sentinel->next;
    while (odd != NULL && odd->next != NULL)
    {
        ListNode *even = odd->next;
        odd->next = even->next;
        even->next = NULL;
        even_tail->next = even;
        even_tail = even;
        odd = odd->next;
    }
}
```

#### 复杂度分析

一次扫描即可完成，时间 $O(n)$，辅助空间 $O(1)$。

### 以中点为界：最大孪生和与链表重排

从数组两端读数很容易，但单链表只能沿 `next` 前进。若要先用到最后一项、再用倒数第二项，可以把后半段拆开并反转。这样，原来的倒序就变成新链的正向遍历顺序。

#### 公共步骤：找中点并反转后半段

对于非空表，从首数据结点同时出发：快指针每次走两步，慢指针走一步；当 `fast->next == NULL` 或 `fast->next->next == NULL` 时停止。慢指针停在前半段末尾。偶数长度时两半同长；奇数长度时前半段多一个中间结点。例如，长度为 $5$ 时，快指针依次到第 $1,3,5$ 位，慢指针依次到第 $1,2,3$ 位。

记住慢指针的后继，在此断开两段。反转后半段时，每一步先保存当前结点原来的后继，再让当前结点指向已经反转的前缀。这样即使把箭头转向，仍然知道从哪里继续。例如，`4 → 5 → NULL` 先变为以 `4 → NULL` 开头的已反转部分，再把 `5` 接到 `4` 前面，得到 `5 → 4 → NULL`。

#### 最大孪生和：让孪生结点同时出现在段首

在非空偶数长度的表中，第 $i$ 个结点与第 $n-i+1$ 个结点配对。反转后半段后，从两个段首同步扫描，就能依次读出这些配对。例如 `-8 → -3 → -2 → -4` 拆成 `-8 → -3` 和 `-2 → -4`，后段反转成 `-4 → -2`。第一对的和为 $-12$，第二对为 $-5$，最大值是 $-5$。因此应以第一对初始化最大值，不能把 `0` 当初始最大值。

**约定与边界。** 空表没有最大值，奇数长度不满足题设。求和必须保证结果可表示，例如限制输入取值范围或使用带溢出检查的加法。如果接口承诺保持输入不变，算完须把后半段反转回来并重新接上。

#### 首尾交替重排：从两段交替取结点

所求的次序是 $(a_1,a_n,a_2,a_{n-1},\ldots)$。反转后半段后，前段从首项开始提供结点，后段从原尾项开始提供结点，不需要再回到原链中寻找倒数位置。

![链表重排的三步：中分、反转后半、交替合并](images/reorder.svg)

以 `1 → 2 → 3 → 4 → 5` 为例，先断成 `1 → 2 → 3` 和 `4 → 5`，再把后段反转为 `5 → 4`。第一次把 `5` 插到 `1` 后面，结果暂为 `1 → 5 → 2 → 3`，后段还剩 `4`。第二次把 `4` 插到 `2` 后面，得到 `1 → 5 → 2 → 4 → 3`。后段此时已经耗尽，正中的 `3` 自然留在末尾。两段同长时也以后段耗尽为结束条件。

每次改链之前先保存两段各自的后继，才能继续处理剩余结点。中分后先切断前段原有的尾链接，防止在穿插过程中把结点接成环。

**约定与边界。** 空表先返回，单结点表也无需重排。重排只修改链接，不改数据。

#### 复杂度分析

找中点、反转和同步扫描或穿插各只需线性时间。两题都可在 $O(n)$ 时间、$O(1)$ 辅助空间内完成；最大孪生和即使最后要恢复链表，复杂度也不变。

### 一元多项式：把加法变成有序合并

多项式 $P(x)=\sum_{i=0}^n a_i x^i$ 可以存成以指数为下标的系数表。指数密集时这样的表示紧凑，给出指数即可直接取系数。然而，$2+x^{1000}$ 只有两项，若用数组，仍要为大量零系数留位置。

稀疏时可以改用链表：每个结点存非零系数、非负指数与后继，按指数**严格递增**排列，同一指数至多存一项。于是 $2+x^{1000}$ 只需两个数据结点；零多项式没有非零项，用空表表示。

#### 算法思想：比较两个最小的未处理指数

要把 $B$ 并入 $A$，分别指向两表当前的未处理项，并用一个前驱记录 $A$ 中已处理部分的尾部。由于两表都按指数递增，当前指数较小的一项不可能在另一表后续找到同类项，可以直接保留。若指数相同，两项只能合并成一项，或者相互抵消。

1. $A$ 的当前指数较小：保留当前 $A$ 项，推进结果尾部和 $A$ 的指针。
2. $B$ 的当前指数较小：把当前 $B$ 项摘下，插在当前 $A$ 项之前，推进结果尾部和 $B$ 的指针。
3. 两个当前指数相同：把系数相加。和非零则改写 $A$ 项的系数并保留该项；和为零则摘下并释放该 $A$ 项。无论哪种情况，都摘下并释放已合并的 $B$ 项，两表都推进到下一未处理项。若两项抵消，结果尾部不前移。
4. 一表用尽时，另一表剩余部分已经有序。若剩的是 $A$，无需改变剩余链接；若剩的是 $B$，把剩下的整段接进 $A$。

例如，取 $A=2+3x^2+4x^4$，$B=5x-3x^2+x^5$。先保留指数为 $0$ 的 $2$，再接入指数为 $1$ 的 $5x$。指数 $2$ 的两项抵消，两个结点都释放。随后保留 $4x^4$，最后把 $B$ 剩下的 $x^5$ 接到末尾。结果为 $2+5x+4x^4+x^5$。

#### 接口约定与所有权

上述做法是**破坏式相加**：两表原先各自独占结点且互不重叠。完成后 $A$ 拥有所有结果结点，$B$ 为空，两个头结点都保留。空输入和全抵消也按上述规则处理；已释放项的借用指针失效。系数类型必须能表示和；浮点实现应事先约定如何判定零。如果两张输入表都必须保留，就应另建结果链，不得转移或释放输入结点。

#### 复杂度分析

每轮比较至少处理一项，含定位时间为 $O(m+n)$，其中 $m,n$ 是两表输入的非零项数。破坏式实现只需维护少量指针，额外空间 $O(1)$。

## 必考模板：九段可以默写的代码

本节把最常考的九类题整理成可以直接默写的代码。每段都遵循本章的接口约定；考题若给的是无头结点单链表，把 `sentinel->next` 换成头指针变量、最后把结果写回头指针即可。

### 1. 单链表就地逆置

#### 算法思想

逆置不需要新结点，只要让每个结点反过来指向前一个。逐个处理时，当前结点原来的后继会丢失，所以必须先把它存下来。`reversed` 始终指向已经反转好的那一段，`node` 指向还没处理的第一项。以 `1 → 2 → 3` 为例：处理 `1` 后 `reversed` 是 `1`，处理 `2` 后是 `2 → 1`，处理 `3` 后是 `3 → 2 → 1`。头插法建表得到的顺序恰好是输入的逆序，正是因为它每一步都在做同样的事。

#### 接口约定

输入为带头结点的无环单链表。只改链接，不分配、不释放、不改数据；结点地址不变，借用指针仍指向原结点。空表与单结点表不需要特判。

#### 代码实现

```c
void list_reverse(ListNode *sentinel)
{
    ListNode *reversed = NULL;
    ListNode *node = sentinel->next;
    while (node != NULL)
    {
        ListNode *next = node->next;
        node->next = reversed;
        reversed = node;
        node = next;
    }
    sentinel->next = reversed;
}
```

#### 复杂度分析

每个结点恰好改一次链接，时间 $O(n)$，辅助空间 $O(1)$。

### 2. 两个有序单链表归并

#### 算法思想

两表都按值非降序时，当前最小的未处理项一定在两表表首之一，取较小者尾插到结果即可；值相等时取前者，结果才是稳定的。以 `1 → 4 → 6` 与 `2 → 4 → 5` 为例，依次取 `1`、`2`、`4`（前者）、`4`（后者）、`5`、`6`。栈上的临时头结点让「结果为空」不必特判，最后把整条结果链交给 `dest`。

#### 接口约定与所有权

两表都须按值非降序，`dest` 与 `source` 必须是两个不同的头结点。这是破坏式归并：`source` 的数据结点全部转归 `dest`，`source` 变成空表；不分配也不释放，两个头结点都保留，结点地址不变。

#### 代码实现

```c
void list_merge_sorted(ListNode *dest, ListNode *source)
{
    ListNode local = {0};
    ListNode *tail = &local;
    ListNode *a = dest->next;
    ListNode *b = source->next;
    while (a != NULL && b != NULL)
    {
        if (a->value <= b->value)
        {
            tail->next = a;
            a = a->next;
        }
        else
        {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = a != NULL ? a : b;
    dest->next = local.next;
    source->next = NULL;
}
```

#### 复杂度分析

每个结点只接一次链，时间 $O(m+n)$，辅助空间 $O(1)$（临时头结点在栈上）。

### 3. 两个有序顺序表归并

#### 算法思想

三个下标分别指向两表当前项与结果末尾，每次把较小者写入结果；一表用尽后，另一表剩下的部分已经有序，整段复制即可。值相等时取前者，结果稳定。以 `[1, 3, 5]` 与 `[2, 3, 6]` 为例，结果为 `[1, 2, 3, 3, 5, 6]`。

#### 接口约定

`a`、`b` 须非降序，`out` 不得与 `a`、`b` 的存储重叠。`a` 与 `b` 的长度之和超过 `SEQ_CAPACITY` 时返回 `false`，此时 `out` 不变；成功时 `out` 的有效区间被整体覆盖。

#### 代码实现

```c
bool seq_merge_sorted(const SeqList *a, const SeqList *b, SeqList *out)
{
    if (a->length + b->length > SEQ_CAPACITY)
    {
        return false;
    }
    int i = 0;
    int j = 0;
    int write = 0;
    while (i < a->length && j < b->length)
    {
        if (a->data[i] <= b->data[j])
        {
            out->data[write++] = a->data[i++];
        }
        else
        {
            out->data[write++] = b->data[j++];
        }
    }
    while (i < a->length)
    {
        out->data[write++] = a->data[i++];
    }
    while (j < b->length)
    {
        out->data[write++] = b->data[j++];
    }
    out->length = write;
    return true;
}
```

#### 复杂度分析

两表各扫描一遍，时间 $O(m+n)$；除输出外辅助空间 $O(1)$。

### 4. 两个有序顺序表求交集

#### 算法思想

两个下标同步扫描：当前项较小的一方前进，相等则保留该项并同时前进。因为两表有序，被跳过的项在另一表中只可能已经错过，不可能再出现。重复值按重数取较小者：`[1, 1, 2, 5]` 与 `[1, 2, 2, 7]` 的交集是 `[1, 2]`。

#### 接口约定

两表须非降序，且不得是同一个对象。结果就地写回 `a` 的前缀，`a` 的长度变为交集大小，`b` 不变；保留项保持原相对顺序。

#### 代码实现

```c
void seq_intersect_sorted(SeqList *a, const SeqList *b)
{
    int i = 0;
    int j = 0;
    int write = 0;
    while (i < a->length && j < b->length)
    {
        if (a->data[i] < b->data[j])
        {
            ++i;
        }
        else if (a->data[i] > b->data[j])
        {
            ++j;
        }
        else
        {
            a->data[write++] = a->data[i];
            ++i;
            ++j;
        }
    }
    a->length = write;
}
```

#### 复杂度分析

两个下标都只向前走，时间 $O(m+n)$，辅助空间 $O(1)$。

### 5. 两个链表的第一个公共结点

#### 算法思想

两条链从某个结点起共用同一段（Y 形）。公共结点由地址唯一确定，所以比较的是指针而不是值。先数出两表长度，让较长的那条先走长度差步，此后两指针同步前进，第一个地址相同的结点就是公共结点；同步走到 `NULL` 仍不相同，说明没有公共结点。以 `5 → 6` 接公共段 `7 → 8`、另一条 `4` 接同一段为例：长度差为 $1$，长链先走到 `6`，再同步前进便在 `7` 相遇。

#### 接口约定

两个参数都是首数据结点指针（带头结点时传 `sentinel.next`），两条链都须无环。函数不修改链；返回借用指针，没有公共结点时返回 `NULL`。

#### 代码实现

```c
static int list_count(const ListNode *first)
{
    int count = 0;
    for (const ListNode *node = first; node != NULL; node = node->next)
    {
        ++count;
    }
    return count;
}

ListNode *list_first_common(ListNode *a_first, ListNode *b_first)
{
    int difference = list_count(a_first) - list_count(b_first);
    ListNode *longer = difference >= 0 ? a_first : b_first;
    ListNode *shorter = difference >= 0 ? b_first : a_first;
    for (int i = difference >= 0 ? difference : -difference; i > 0; --i)
    {
        longer = longer->next;
    }
    while (longer != NULL && longer != shorter)
    {
        longer = longer->next;
        shorter = shorter->next;
    }
    return longer;
}
```

#### 复杂度分析

求长与同步扫描各走一遍两条链，时间 $O(m+n)$，辅助空间 $O(1)$。

### 6. 顺序表循环左移 $k$ 位

#### 算法思想

三次逆置即可。把整个区间逆置，再分别逆置前 `length - shift` 项和后 `shift` 项。以 `[1, 2, 3, 4, 5]`、`k = 2` 为例：整体逆置得 `[5, 4, 3, 2, 1]`；逆置前 $3$ 项得 `[3, 4, 5, 2, 1]`；逆置后 $2$ 项得 `[3, 4, 5, 1, 2]`，正是左移两位。区间逆置只交换两端，不需要额外空间。

#### 接口约定

`k` 须非负，可以大于表长，函数内部按 `k % length` 归一。空表以及归一后位移为 $0$ 时表不变。表长不变，元素只做搬移。

#### 代码实现

```c
static void seq_reverse_range(SeqList *list, int from, int to)
{
    while (from < to)
    {
        int value = list->data[from];
        list->data[from++] = list->data[to];
        list->data[to--] = value;
    }
}

void seq_rotate_left(SeqList *list, int k)
{
    if (list->length == 0)
    {
        return;
    }
    int shift = k % list->length;
    if (shift == 0)
    {
        return;
    }
    seq_reverse_range(list, 0, list->length - 1);
    seq_reverse_range(list, 0, list->length - shift - 1);
    seq_reverse_range(list, list->length - shift, list->length - 1);
}
```

#### 复杂度分析

三趟区间逆置各扫过一段，总时间 $O(n)$，辅助空间 $O(1)$。

### 7. 约瑟夫问题

#### 算法思想

$n$ 人围成一圈，从 $1$ 开始报数，报到 $k$ 的人出列，问最后剩下谁。用循环链表模拟最直观：每轮沿 `next` 走 $k$ 步，摘下那个结点。但若只问存活者，可以倒着推：只剩 $1$ 人时他的相对位置是 $0$；人数从 $i-1$ 增加到 $i$ 时，存活者的新位置是「原位置加 $k$ 再对 $i$ 取模」。于是 $f(1)=0$，$f(i)=(f(i-1)+k)\bmod i$，最后加 $1$ 换回从 $1$ 起的编号。

#### 接口约定

要求 `n >= 1`、`k >= 1`，返回 $1$ 到 $n$ 之间的编号。若题目要求出列顺序，仍须用循环链表或数组模拟，递推式给不出中间次序。

#### 代码实现

```c
int josephus_survivor(int n, int k)
{
    int survivor = 0;
    for (int i = 2; i <= n; ++i)
    {
        survivor = (survivor + k) % i;
    }
    return survivor + 1;
}
```

#### 复杂度分析

递推 $n-1$ 轮，时间 $O(n)$，辅助空间 $O(1)$；循环链表模拟法则需要 $O(n)$ 空间建圈，每轮 $O(k)$。

### 8. 求环的入口结点

#### 算法思想

先用快慢指针找到相遇点；相遇后让一个指针回到表首，两个指针都每次走一步，再次相遇处就是入口。设表首到入口的距离为 $a$，入口到相遇点的距离为 $b$，环长为 $c$。慢指针走了 $a+b$，快指针走了它的两倍，两者之差 $a+b$ 是 $c$ 的整数倍，因此 $a$ 与 $c-b$ 模 $c$ 同余：从表首走 $a$ 步与从相遇点走 $a$ 步会同时落在入口。

#### 接口约定

参数是首数据结点指针（带头结点时传 `sentinel.next`），不修改链。无环时返回 `NULL`；有环时返回的借用指针指向入口结点。

#### 代码实现

```c
ListNode *list_cycle_entry(ListNode *first)
{
    ListNode *slow = first;
    ListNode *fast = first;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast)
        {
            ListNode *entry = first;
            while (entry != slow)
            {
                entry = entry->next;
                slow = slow->next;
            }
            return entry;
        }
    }
    return NULL;
}
```

#### 复杂度分析

找相遇点与找入口各扫过不超过表长加环长的结点数，时间 $O(n)$，辅助空间 $O(1)$。

### 9. 静态链表

#### 算法思想

用数组槽位加游标实现链表：槽 `0` 作头结点，游标 `0` 表示链尾；未使用的槽另串成一条空闲链，取用与归还都是 $O(1)$。插入时先从空闲链取槽，再让新槽指向原后继、让前驱改指新槽；删除时让前驱绕过被删槽，再把被删槽接回空闲链首。数组可以直接访问槽号，却不能直接访问逻辑第 $i$ 项，所以按位序访问仍是 $O(n)$。

#### 接口约定

`prev` 必须是当前链中的槽号（头结点 `0` 或某个数据槽）；已被删除或仍在空闲链中的槽号不是合法前驱。空闲链为空（`free_head == 0`）时插入返回 `false`，表不变。表头插入就是 `static_list_insert_after(list, 0, value)`；尾插须先沿游标找到尾槽。

#### 代码实现

```c
#define STATIC_CAPACITY 1024

typedef struct
{
    int value;
    int next;
} StaticNode;

typedef struct
{
    StaticNode slots[STATIC_CAPACITY];
    int free_head;
    int length;
} StaticList;

void static_list_init(StaticList *list)
{
    list->slots[0].next = 0;
    for (int i = 1; i < STATIC_CAPACITY - 1; ++i)
    {
        list->slots[i].next = i + 1;
    }
    list->slots[STATIC_CAPACITY - 1].next = 0;
    list->free_head = 1;
    list->length = 0;
}

bool static_list_insert_after(StaticList *list, int prev, int value)
{
    if (list->free_head == 0)
    {
        return false;
    }
    int slot = list->free_head;
    list->free_head = list->slots[slot].next;
    list->slots[slot].value = value;
    list->slots[slot].next = list->slots[prev].next;
    list->slots[prev].next = slot;
    ++list->length;
    return true;
}

bool static_list_delete_after(StaticList *list, int prev)
{
    int slot = list->slots[prev].next;
    if (slot == 0)
    {
        return false;
    }
    list->slots[prev].next = list->slots[slot].next;
    list->slots[slot].next = list->free_head;
    list->free_head = slot;
    --list->length;
    return true;
}

int static_list_find_first(const StaticList *list, int value)
{
    for (int slot = list->slots[0].next; slot != 0; slot = list->slots[slot].next)
    {
        if (list->slots[slot].value == value)
        {
            return slot;
        }
    }
    return -1;
}
```

#### 复杂度分析

初始化要串好整条空闲链，耗时 $O(\text{STATIC\_CAPACITY})$。已知前驱槽号时插入、删除都是 $O(1)$（含取还空闲槽）；按值查找与沿游标找尾都是 $O(n)$；长度由 `length` 字段缓存，求长 $O(1)$。

## 思考题

### 1. 一趟找倒数第 $k$ 个结点

**题目。** 给定链表和整数 $k$，不先求表长，找出倒数第 $k$ 个数据结点。若 $k\le 0$ 或表中不足 $k$ 项，返回不存在。

**思路。** 先想：如果一个指针比另一个指针领先 $k$ 步，当领先的指针刚好到达 `NULL`，落后的指针离 `NULL` 还有几步？让两指针都从首数据结点出发，先让领先指针单独走 $k$ 步；走满前就遇到 `NULL`，说明表太短。走满后让两指针同步前进，直到领先者到达 `NULL`。用 $k=n$ 检查边界：领先者刚走满 $k$ 步就到 `NULL`，落后者尚未移动，恰好指向首项。时间 $O(n)$。

**约定与代码。** 传入带头结点的无环单链表与整数 `k`，不修改链，返回借用指针；`k <= 0` 或表中不足 `k` 项时返回 `NULL`。

```c
ListNode *list_nth_from_end(ListNode *sentinel, int k)
{
    if (k <= 0)
    {
        return NULL;
    }
    ListNode *ahead = sentinel->next;
    for (int i = 0; i < k; ++i)
    {
        if (ahead == NULL)
        {
            return NULL;
        }
        ahead = ahead->next;
    }
    ListNode *behind = sentinel->next;
    while (ahead != NULL)
    {
        ahead = ahead->next;
        behind = behind->next;
    }
    return behind;
}
```

### 2. 偶数长度时取第一个中间结点

**题目。** 奇数长度时返回唯一的中点；偶数长度时返回前一个中点。空表返回不存在。

**思路。** 先在 `1 → 2 → 3 → 4` 上试走：从 `1` 同时出发，慢指针走一步到 `2`，快指针走两步到 `3`。如果允许快指针再前进一轮并走到 `NULL`，慢指针就会落在 `3`，与题意不符。因此，只在快指针接下来还能走两步并落在数据结点上时推进二者。在 `1 → 2 → 3 → 4 → 5` 上再检查一次，快指针能走到 `5`，此时慢指针在唯一中点 `3`。时间 $O(n)$，额外空间 $O(1)$。

**约定与代码。** 传入带头结点的无环单链表，不修改链；空表返回 `NULL`，非空表返回借用指针。

```c
ListNode *list_middle_first(ListNode *sentinel)
{
    ListNode *slow = sentinel->next;
    ListNode *fast = sentinel->next;
    while (fast != NULL && fast->next != NULL && fast->next->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}
```

### 3. 以给定 $x$ 划分单链表

**题目。** 给定阈值 $x$，把值小于 $x$ 的结点移到其余结点之前，并保持小于 $x$ 的这一组的原相对顺序。

**思路。** 回想非负数分区，先考虑怎样在收集一组时不打乱它的顺序：每次找到合适的结点，把它尾插而不是头插。这里可以为两组各准备一条临时带头链。扫描时先保存后继、摘下当前结点，再按 `value < x` 的真假尾插。最后把两组相接，两组内部都保持原序，比只要求前组稳定更强。用全小于 $x$、全不小于 $x$ 两种输入检查空组，临时头结点可以统一处理。时间 $O(n)$，辅助空间 $O(1)$，不改变载荷或结点的最终所有权。

**约定与代码。** 传入带头结点的无环单链表，只重接已有结点，不分配、不释放、不改数据；结点地址不变，两组内部都保持原相对顺序。

```c
void list_partition_by_value(ListNode *sentinel, int x)
{
    ListNode less_sentinel = {0};
    ListNode rest_sentinel = {0};
    ListNode *less_tail = &less_sentinel;
    ListNode *rest_tail = &rest_sentinel;
    ListNode *node = sentinel->next;
    while (node != NULL)
    {
        ListNode *next = node->next;
        node->next = NULL;
        if (node->value < x)
        {
            less_tail->next = node;
            less_tail = node;
        }
        else
        {
            rest_tail->next = node;
            rest_tail = node;
        }
        node = next;
    }
    less_tail->next = rest_sentinel.next;
    sentinel->next = less_sentinel.next;
}
```

### 4. 交换相邻的奇、偶位结点

**题目。** 按原位序交换 $(1,2),(3,4),\ldots$ 中的每一对相邻结点；若尾部落单，保留它。

**思路。** 先只画一对：`prev → first → second → 后续`。交换后 `first` 要接到哪里？先让 `first->next` 保存 `second` 原来的后续，才能放心把 `second->next` 改成 `first`，再令 `prev->next` 指向 `second`。完成一对后，`first` 已在这对的末尾，正好是下一对的 `prev`。用 `1 → 2 → 3` 检查停止条件：只有首对完整，结果为 `2 → 1 → 3`。时间 $O(n)$，辅助空间 $O(1)$。

**约定与代码。** 传入带头结点的无环单链表，只改链接；结点地址与载荷不变，落单的尾结点留在原位。

```c
void list_swap_pairs(ListNode *sentinel)
{
    ListNode *prev = sentinel;
    while (prev->next != NULL && prev->next->next != NULL)
    {
        ListNode *first = prev->next;
        ListNode *second = first->next;
        ListNode *rest = second->next;
        second->next = first;
        first->next = rest;
        prev->next = second;
        prev = first;
    }
}
```

### 5. 让值的奇偶与顺序表下标的奇偶一致

**题目。** 表中奇数和偶数一样多（因此表长为偶数）。调整元素，使偶下标上都是偶数、奇下标上都是奇数。不要求稳定。

**思路。** 先看 `[3, 2, 4, 1]`：下标 `0` 上的 `3` 和下标 `1` 上的 `2` 都放错了，交换一次能修好两个位置。用两个下标分别从 `0`、`1` 开始，各以步长 $2$ 寻找这两类错位项，找到一对就交换。由于奇偶两类的值一样多，而奇偶两类下标也一样多，两个方向的错位数相等；因此一边找完时，另一边不会剩下错位项。判断奇数用 `value % 2 != 0`，以兼容负奇数。空表已满足条件。算法不保证稳定，时间 $O(n)$，辅助空间 $O(1)$。

**约定与代码。** 表长须为偶数且奇偶各半，否则不保证结果；只交换元素，不改变表长。

```c
void seq_parity_align(SeqList *list)
{
    int even = 0;
    int odd = 1;
    while (even < list->length && odd < list->length)
    {
        while (even < list->length && list->data[even] % 2 == 0)
        {
            even += 2;
        }
        while (odd < list->length && list->data[odd] % 2 != 0)
        {
            odd += 2;
        }
        if (even < list->length && odd < list->length)
        {
            int value = list->data[even];
            list->data[even] = list->data[odd];
            list->data[odd] = value;
            even += 2;
            odd += 2;
        }
    }
}
```
