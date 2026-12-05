# 线性表

## 逻辑结构：顺序与存放位置无关

线性表是同一类型的有限序列 $L=(a_1,a_2,\ldots,a_n)$，$n$ 是表长。若用二元组 $(D,R)$ 表示，$D$ 是表中各元素实例，$R=\{\langle a_i,a_{i+1}\rangle\mid 1\le i<n\}$ 是直接后继关系。元素值可以相等，但不同位置的元素是不同实例，不能因为值相等就把它们合成一个。首元素无直接前驱，尾元素无直接后继，其余位置各有一个直接前驱和一个直接后继；$n=0$ 时是空表，两个集合均为空。

**位序**由逻辑顺序决定。本章用 $a_i$ 表示第 $i$ 个元素（从 1 起），用 C 下标 `i - 1` 指同一元素（从 0 起）。**结点**是链式结构中的存储单元，由数据和链接组成，不是数据值本身。下面用 `int` 作为载荷；各表的长度均可用 `int` 表示。除特别说明外，传入的表和输出对象须有效，输出对象不得与表的存储重叠。

## 顺序表：用地址计算定位

顺序表把元素按逻辑顺序存入连续单元。若每个元素占 $c$ 字节，则 $\operatorname{Loc}(a_i)=\operatorname{Loc}(a_1)+(i-1)c$。因此给定下标就能在 $O(1)$ 时间取值，这叫**随机存取**；给定值则不能由地址公式直接求位置，除非有另外的条件，例如表有序，可折半查找。

以下采用定长内嵌数组。`length` 是有效元素数，不是最后一个下标；不变量是 `0 <= length <= SEQ_CAPACITY`，有效段为 `data[0..length)`。`seq_init` 只把调用者提供的表置空，不需要清零数组。`seq_build` 从不与表重叠的输入数组复制 `count` 个值；`count` 为 0 时输入可为 `NULL`，为合法正数时必须可读。越界时返回 `false`，表不变。这里不由建表函数读输入；若要从流中建表，应由调用者处理结束条件及输入错误。

```c
#include <stdbool.h>
#include <stdlib.h>

#define SEQ_CAPACITY 1024

typedef struct
{
    int data[SEQ_CAPACITY];
    int length;
} SeqList;

void seq_init(SeqList *list) { list->length = 0; }

bool seq_build(SeqList *list, const int *values, int count)
{
    if (count < 0 || count > SEQ_CAPACITY) { return false; }
    for (int i = 0; i < count; ++i) { list->data[i] = values[i]; }
    list->length = count;
    return true;
}

int seq_length(const SeqList *list) { return list->length; }

bool seq_get(const SeqList *list, int index, int *value)
{
    if (index < 0 || index >= list->length) { return false; }
    *value = list->data[index];
    return true;
}

int seq_find_first(const SeqList *list, int value)
{
    for (int i = 0; i < list->length; ++i)
    {
        if (list->data[i] == value) { return i; }
    }
    return -1;
}

bool seq_insert_at(SeqList *list, int index, int value)
{
    if (index < 0 || index > list->length || list->length == SEQ_CAPACITY) { return false; }
    for (int i = list->length; i > index; --i) { list->data[i] = list->data[i - 1]; }
    list->data[index] = value;
    ++list->length;
    return true;
}

bool seq_delete_at(SeqList *list, int index)
{
    if (index < 0 || index >= list->length) { return false; }
    --list->length;
    for (int i = index; i < list->length; ++i) { list->data[i] = list->data[i + 1]; }
    return true;
}
```

插入选的是**间隙** `0 <= index <= length`，包含空表中的唯一间隙和非空表的尾后间隙；必须从后向前搬，避免覆盖还未搬走的值。删除和取值选的是**元素** `0 <= index < length`；删除后从前向后补空位。查找返回首次匹配的下标，未找到返回 `-1`。凡返回 `false`，都不改变表和输出值。

![顺序表下标 1 插入 X：从 D 开始向右搬移后缀](images/array-insert.svg)

例如，向 `[A, B, C, D]` 的下标 1 插入 `X`，先把 `D` 搬到空出的下标 4，再依次搬 `C`、`B`，最后把 `X` 写入下标 1。

建表复制 $n$ 项，耗时 $O(n)$；求长、按下标取值（含检查）是 $O(1)$；按值查找最坏 $O(n)$。在长度为 $n$ 的表中，按下标插入移动 $n-\text{index}$ 项，删除移动 $n-1-\text{index}$ 项，定位本身不占线性时间；若各位置等可能，平均移动次数分别为 $n/2$ 和 $(n-1)/2$。未满时在尾部插入不搬移，耗时 $O(1)$。定长表过大会留空，过小则无法继续插入；采用动态数组时可扩容，但触发扩容的单次追加还要计入复制成本。

## 单链表：用链接表达顺序

单链表的结点不要求连续存放，`next` 指向下一个结点，线性链的最后一个 `next` 为 `NULL`。无头结点时，头指针直接指向首个数据结点（开始结点），空表的头指针是 `NULL`。带头结点时，头指针指向一个不存放有效载荷的 **头结点** `sentinel`，`sentinel->next` 才指向首个数据结点；空表只是这个链接为 `NULL`。这样首个数据结点也有一个物理前驱，修改首链接与修改其他前驱的链接可以用同一段代码。

### 建表与清理

调用者提供头指针变量或头结点，例如 `ListNode *first = NULL;`、`ListNode sentinel = {0};`。下面两个建表函数要求输出链接原来为空：无头结点传 `&first`，有头结点传 `&sentinel.next`。长度为零时 `values` 可为 `NULL`；长度为正时须有 `count` 个可读值。成功后该链接拥有新分配的所有数据结点；长度为负或分配失败时返回 `false`，已申请的部分全部回收，输出链接不变。`list_clear` 释放所传链接拥有的整条无环链并把链接置空，不释放链接所在的对象（例如头结点）；调用者不再持有可用的数据结点指针。

```c
typedef struct ListNode
{
    int value;
    struct ListNode *next;
} ListNode;

static ListNode *list_node_create(int value, ListNode *next)
{
    ListNode *node = malloc(sizeof *node);
    if (node != NULL) { *node = (ListNode){.value = value, .next = next}; }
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
    if (count < 0) { return false; }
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
    if (count < 0) { return false; }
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

头插把新结点的 `next` 指向原先的首结点，再改首链接，所以建成后与输入逆序。尾插把新结点接在当前尾结点后，再更新尾指针，成表顺序与输入一致。无头结点的尾插若直接维护 `first` 和 `tail`，第一次要改 `first`，后续才改 `tail->next`；此处用临时头结点把两种情况合一，离开函数时只交付数据链。两种建表均为 $O(n)$ 时间，除新建结点外仅用 $O(1)$ 辅助空间。

### 查找、插入和删除

以下操作使用带头结点的无环单链表。`list_at` 和 `list_find_first` 分别按下标、按值查找，失败返回 `NULL`；成功返回可修改的**借用指针**，不交付所有权。`list_length` 只数数据结点，不计头结点。对于 `list_insert_after`，调用者须提供有效的已定位前驱（也可以是头结点）；其他修改操作从头结点定位，不要求调用者另行查找前驱。按结点查找用地址而不是值来匹配；目标须为 `NULL` 或仍存活的结点，头结点和表外结点不匹配。

```c
int list_length(const ListNode *sentinel)
{
    int length = 0;
    for (const ListNode *node = sentinel->next; node != NULL; node = node->next) { ++length; }
    return length;
}

static ListNode *list_predecessor_at(ListNode *sentinel, int index)
{
    if (index < 0) { return NULL; }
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
    while (prev->next != NULL && prev->next != target) { prev = prev->next; }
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
        if (node->value == value) { return node; }
    }
    return NULL;
}

bool list_insert_after(ListNode *prev, int value)
{
    ListNode *node = list_node_create(value, prev->next);
    if (node == NULL) { return false; }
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
    if (prev == NULL || prev->next == NULL) { return false; }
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
    while (prev->next != NULL && prev->next->value <= value) { prev = prev->next; }
    return list_insert_after(prev, value);
}
```

前插必须找到目标的前驱，再转为后插；用「先后插，再交换数据」会改变结点与数据的对应关系，不等价。`list_insert_at` 和顺序表一样接受尾后间隙：找到前驱即可，不要求该前驱已有后继。`list_delete_at` 则必须真的有待删结点。`list_insert_sorted` 要求原表按值非降序排列，越过已有的等值结点后再插入。插入成功后新结点归表所有；删除释放指定结点，指向它的指针失效，其他结点的地址不变。位置、目标或分配导致操作失败时不改表。

已知前驱时，插入和删除的链接操作为 $O(1)$；只有目标指针不等于已知前驱。求长、按下标或按值定位、按结点前插或删除、有序插入，含定位均最坏 $O(n)$。本节不缓存尾指针和长度，所以单独追加也要先找到尾部；建表时保留已知的 `tail` 才能逐次常数时间尾插。

### 就地稳定分区：非负数在前

对带头结点的无环单链表，把非负数移到负数之前，两个组各自保持原相对顺序（**稳定**）。只重接已有结点，不分配、不释放、不交换数据，头结点不变，原来的借用结点指针仍指向原结点。

让 `prev` 指向已处理的非负前缀末端（没有非负元素时指向头结点），下一待判结点始终为 `prev->next`。遇到非负数就让 `prev` 前移；遇到负数则从 `prev` 后摘下它，尾插到临时负数链，`prev` 不动，才能检查刚接回来的后继。扫描结束时，`prev` 在非负链的末端，接上负数链即可。空表、全负或全非负不需要特判。

![稳定分区的中间状态：已摘下 −2，下一步摘 −5](images/stable-partition.svg)

图中已经从 `0 → -2 → -5 → 3` 摘下了 `-2`。实线表示当前指针，虚线表示下一步操作：把 `-5` 摘下，接到负数链尾 `-2` 之后。`prev` 仍指向 `0`，因此接下来检查的是 `3`。最终次序为 `0 → 3 → -2 → -5`。

```c
void list_partition_nonnegative_first(ListNode *sentinel)
{
    ListNode negative_sentinel = {0};
    ListNode *negative_tail = &negative_sentinel;
    ListNode *prev = sentinel;
    while (prev->next != NULL)
    {
        ListNode *node = prev->next;
        if (node->value >= 0) { prev = node; }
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

每轮恰好处理一个结点，时间 $O(n)$，辅助空间 $O(1)$。临时头结点在栈上，只使用它的 `next`；最终没有任何链接指向它。

## 循环链表：改变结束条件

![带头结点的单向循环和双向循环，两种环各含两个数据结点](images/rings.svg)

图中单向环的 `tail` 指向末项，它的后继是头结点；双向环中头结点既可循 `next` 找到首项，也可循 `prev` 找到末项。

### 单向循环链表

带头结点的单向循环链表把最后一个结点的 `next` 接回头结点，空表的头结点指向自己。从任一结点沿环都能访问整个表；从首个数据结点开始遍历时，遇到头结点就结束而不是等待 `NULL`。若只存头指针，取首 $O(1)$，取尾 $O(n)$；若存尾指针，`tail->next` 是头结点，`tail->next->next` 是非空表的首数据结点，取首、取尾都是 $O(1)$。空表规定 `tail` 指向头结点，不应把它当成数据。

只存头指针时，串联两张表要先分别从各自的头结点走到尾部（空表的尾就是头结点），再接链，定位花 $O(n+m)$ 时间。下面保存尾指针，`circular_list_append` 把两张**互不相交**的表按「目标在前、来源在后」串联。它把源数据链的所有权转给目标，源表恢复为空环，不释放任一头结点，存活数据结点的地址不变。表对象和头结点由调用者提供；头结点地址在使用期间须保持不变，不得共用。`circular_list_init` 用于尚不拥有结点的对象，`circular_list_clear` 释放数据结点并保留可复用的空环。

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
    if (!list_insert_after(list->tail, value)) { return false; }
    list->tail = list->tail->next;
    return true;
}

void circular_list_append(CircularList *dest, CircularList *source)
{
    ListNode *source_sentinel = source->tail->next;
    if (source->tail == source_sentinel) { return; }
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

源为空时不必接链；源不为空时，用目标的尾链接承接源的第一项，把源的尾链接接回目标头结点。目标为空时，其尾正好是头结点，同样可写这个链接。串联和尾插都不需要扫描（$O(1)$）；尾插失败时表不变。清理前先断开环的尾链接，才能按线性链释放，耗时 $O(n)$。

### 双向循环链表

双向结点兼有 `prev` 和 `next`，空表的头结点两个链接都回指自身。对环中任一结点 `node`，都有 `node->prev->next == node` 和 `node->next->prev == node`。`sentinel->next` 和 `sentinel->prev` 分别给出首尾，若等于头结点则没有数据结点。虽然已知结点时可直接找它的前驱、后继，但按位序或按值找结点仍可能需要线性扫描。

`dlist_init` 初始化调用者持有的头结点，要求它尚无待释放的数据结点。前插、后插均要求调用者提供环中已定位的结点，允许它是头结点；成功时新结点归环所有，分配失败不改环。`dlist_delete_node` 要求目标是环中的数据结点，不可删除头结点；删除释放目标并使其借用指针失效。`dlist_clear` 释放数据链而保留空环。头结点不能在环建立后搬动。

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
    if (node == NULL) { return false; }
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

在相邻的 `prev` 和 `next` 之间插入时，先设置新结点的两端，再让两位邻居指向它。删除时让两位邻居互相指向即可，只有一个数据结点时两位邻居都是头结点。前插、后插、删除在**不含定位**时均为 $O(1)$；清理为 $O(n)$。双向环适合已知结点的摘除及频繁的头尾操作，代价是每个结点多一个指针。

## 怎样选择存储结构

| 操作 | 本章顺序表 | 本章无长度缓存、无尾缓存的单链表 |
| --- | --- | --- |
| 取长度或按下标访问 | $O(1)$ | 最坏 $O(n)$ |
| 无序按值查找 | 最坏 $O(n)$ | 最坏 $O(n)$ |
| 在任意下标插入或删除 | 含定位最坏 $O(n)$，主要代价是搬移 | 含定位最坏 $O(n)$，主要代价是找前驱 |
| 已知链接位置的插入或删除 | 仍可能要搬移 | 已知前驱时 $O(1)$ |
| 尾插 | 未满时 $O(1)$ | 含定位 $O(n)$，缓存尾时 $O(1)$ |

按位序频繁读、需要有序折半查找或元素个数已知且要求紧凑存放时，优先考虑顺序表。链式存储可按需分配和回收，避免为最大长度提前预留整块空间，但频繁修改只有在定位代价低时才有优势。结点存储密度是载荷占用量与结点占用量之比。纯载荷数组的有效单元密度为 1，链式结点因链接（及可能的对齐填充）密度小于 1；衡量整个表还要计入数组空闲容量、头结点、分配器开销等，不能直接把单元密度当成总体使用率。

## 拓展：顺序表中的批量处理

### 删除所有指定值

有序表的等值项必连续，无论非降序还是非升序。先找第一个等于 `value` 的下标 `first`，再找连续段的尾后下标 `end`（可能等于 `length`）。未找到时不搬移；否则用后缀 `[end, length)` 覆盖从 `first` 开始的空缺，并减去 `end - first`。也可用适合排序方向的两次折半定位区间，但后缀搬移仍可能为线性时间。

无序表可先过滤到辅助数组再复制回表，时间、辅助空间均为 $O(n)$；也可就地压缩。令 `write` 表示下一个保留值要写的位置，扫描到非目标值才推进 `write`。始终有 `write <= read`，因此不会覆盖未读数据，且顺序不变。后者同样适用于有序表。逐个删除命中项可能重复移动同一后缀，最坏 $O(n^2)$；下面两种批量做法含查找均最坏 $O(n)$，辅助空间 $O(1)$。

```c
void seq_remove_all_sorted(SeqList *list, int value)
{
    int first = seq_find_first(list, value);
    if (first < 0) { return; }
    int end = first + 1;
    while (end < list->length && list->data[end] == value) { ++end; }
    int removed = end - first;
    for (int i = end; i < list->length; ++i) { list->data[i - removed] = list->data[i]; }
    list->length -= removed;
}

void seq_remove_all(SeqList *list, int value)
{
    int write = 0;
    for (int read = 0; read < list->length; ++read)
    {
        if (list->data[read] != value)
        {
            if (write != read) { list->data[write] = list->data[read]; }
            ++write;
        }
    }
    list->length = write;
}
```

### 去重：每个值只留第一次

有序表去重时只需把当前读到的值与已保留的最后一项比较，空前缀直接保留。无序表去重不能只看相邻项，要在整个已保留前缀查找当前值；仍然只在保留时移动它，避免每遇到一个重复值就搬移整个后缀。两者都保持保留项的原顺序，都可处理空表；有序版时间 $O(n)$，无序版最坏 $O(n^2)$，辅助空间均为 $O(1)$。若允许额外的散列表记录已出现的值，无序版可以用 $O(n)$ 空间换取期望 $O(n)$ 时间。

```c
void seq_unique_sorted(SeqList *list)
{
    int write = 0;
    for (int read = 0; read < list->length; ++read)
    {
        if (write == 0 || list->data[read] != list->data[write - 1])
        {
            if (write != read) { list->data[write] = list->data[read]; }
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
        while (i < write && list->data[i] != value) { ++i; }
        if (i == write)
        {
            if (write != read) { list->data[write] = value; }
            ++write;
        }
    }
    list->length = write;
}
```

### 顺序表分区：区分稳定与原地

稳定版与单链表分区的结果要求相同。先统计非负项数以确定分界，再按读入顺序把非负项和负项分别写入工作区的两个连续区间，最后复制回原表。`seq_partition_nonnegative_first_stable` 要求调用者提供长度至少为 `length` 的可写工作区，且不与表重叠；空表可传 `NULL`。含计数和复制耗时 $O(n)$，工作区占 $O(n)$，不转移所有权。

若不要求稳定，左右下标 `left`、`right` 表示尚未确认的闭区间。左边跳过非负项，右边跳过负项；找到一对放错的项，就交换并缩小区间。相遇或交错后停止；只剩一项时无需交换，因为两侧都已归类。`seq_partition_nonnegative_first` 耗时 $O(n)$，额外空间 $O(1)$，但同组内元素可能换序。两种函数均不改变长度。

```c
void seq_partition_nonnegative_first_stable(SeqList *list, int *workspace)
{
    int negative = 0;
    for (int i = 0; i < list->length; ++i)
    {
        if (list->data[i] >= 0) { ++negative; }
    }
    int nonnegative = 0;
    for (int i = 0; i < list->length; ++i)
    {
        int value = list->data[i];
        if (value >= 0) { workspace[nonnegative++] = value; }
        else
        {
            workspace[negative++] = value;
        }
    }
    for (int i = 0; i < list->length; ++i) { list->data[i] = workspace[i]; }
}

void seq_partition_nonnegative_first(SeqList *list)
{
    int left = 0;
    int right = list->length - 1;
    while (left < right)
    {
        while (left < right && list->data[left] >= 0) { ++left; }
        while (left < right && list->data[right] < 0) { --right; }
        if (left < right)
        {
            int value = list->data[left];
            list->data[left++] = list->data[right];
            list->data[right--] = value;
        }
    }
}
```

## 拓展：用下标链接、用指针重组

### 静态链表

静态链表把结点放在同一数组，每个结点由数据域和后继下标组成。这个后继下标叫**游标**，作用相当于 `next`，逻辑次序不必与数组下标大小一致。可约定 0 号单元为头结点，游标值 0 为链尾，数据只用其余单元。已知前驱下标时，插入先取一个空闲槽并让它的游标指向原后继，再改前驱的游标；删除则先让前驱跳过目标，再回收目标槽。

空闲槽可以标记游标为 `-1` 并线性寻找，也可以另用空闲链以常数时间取还槽位；没有空闲槽时插入失败，不可覆盖有效元素。直接访问数组某槽不等于按逻辑下标访问线性表的元素，所以静态链表不支持按逻辑下标随机访问，即使逻辑上有序也不能仅靠这个表示做折半查找。

### 判断链中是否存在环

Floyd 快慢指针从同一个首结点出发，每轮先分别走一、两步，再比较地址。若快指针到达 `NULL` 或不能再走两步，则无环；有环时两指针进入环后，每轮快指针相对慢指针多走一步，模环长的距离终会归零。必须比较结点地址，不能比较载荷。`list_has_cycle` 接收首链接（带头结点的表传 `sentinel.next`），不修改链；空链为无环，自环为有环。时间 $O(n)$（$n$ 为可达的不同结点数），空间 $O(1)$。若结构本来约定为循环表，检测出环不表示结构错误。

### 按原位序奇偶拆成两表

第 1、3、5… 个数据结点留下，第 2、4、6… 个数据结点摘下，按原顺序交给另一个表；这里用的是从 1 起的**位序**，不按值的奇偶判断。调用者提供两个不同的头结点，第一条链无环，第二条链原本为空。每次从当前奇位结点后摘下偶位结点，尾插到偶位链，然后沿剩余链走到下一个奇位结点。末尾只剩一个奇位时无需摘取。整个过程 $O(n)$ 时间、$O(1)$ 辅助空间，不分配或释放结点；转移的数据结点归偶位表，其地址不变。

```c
bool list_has_cycle(const ListNode *first)
{
    const ListNode *slow = first;
    const ListNode *fast = first;
    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) { return true; }
    }
    return false;
}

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

### 以中点为界：最大孪生和与链表重排

- **最大孪生和**：非空偶数长度的表中，第 $i$ 个结点与第 $n-i+1$ 个结点配对。以首数据结点同时初始化快慢指针，当 `fast->next == NULL` 或 `fast->next->next == NULL` 时停止，慢指针在前半段的末尾。断开两半并原地反转后半段：每次先保存下一结点，再反转当前链接。此时两段从头同步扫描，依次得到每对孪生结点。最大值以第一对初始化，不以 0 初始化（值可能全负）；求和须保证结果可表示，例如限定值域或用检查加法。空表无最大值，奇数长度不满足题设。若接口承诺不改变表，计算后要反转后半段并接回。
- **首尾交替重排**：同样定位前半段末尾，空表先返回。切断后反转第二段，再依次从两段各取一个结点穿插成 $(a_1,a_n,a_2,a_{n-1},\ldots)$。两段长度相同或前段多一个结点，后段用完就结束；奇数时正中的结点自然留在尾部。每次改链前先保存两段的后继，避免丢链；断开两段可防止重排时形成环。空表、单结点表无需重排。

两题都可在 $O(n)$ 时间、$O(1)$ 辅助空间完成；重排改变的是链接，不是数据。

![链表重排的三步：中分、反转后半、交替合并](images/reorder.svg)

以 `1 → 2 → 3 → 4 → 5` 为例，切成 `1 → 2 → 3` 和 `4 → 5`，反转第二段得到 `5 → 4`，再穿插得到 `1 → 5 → 2 → 4 → 3`。第二段先耗尽，`3` 留在末尾。

### 一元多项式：把加法变成有序合并

$P(x)=\sum_{i=0}^n a_i x^i$ 可用以指数为下标的系数表表示。指数密集时这既紧凑又能直接取系数；指数稀疏时为大量零项留位置很浪费。改用链表，每个结点保存「非零系数、非负指数、后继」，按指数**严格递增**排列，同指数只存一项；零多项式是空表。

破坏式相加时，可以把 $B$ 中的项并入 $A$。设两表原先独占且结点互不重叠，用指针分别指向两表的当前未处理项，用一个前驱记录 $A$ 中已经处理完的尾部：

1. $A$ 的当前指数较小，保留该项并前移 $A$ 的指针。
2. $B$ 的当前指数较小，从 $B$ 摘下该项，插到 $A$ 当前项之前，然后把结果尾指针移到该项。
3. 指数相等，系数相加。和非零则改写 $A$ 当前系数并保留该项；和为零则从 $A$ 删除并释放该项。不论哪种情况都从 $B$ 摘下并释放已合并的项，两表均推进到下一未处理项。系数类型必须能表示和；浮点实现应先约定零的判定规则。
4. 一表用完后，另一表的剩余项顺序已正确；若有剩余 $B$ 项，将它们整段接进 $A$。最后 $A$ 拥有全部结果结点，$B$ 为空，两个头结点仍在。空输入和全抵消都遵循同一规则。被释放项的借用指针失效。

含定位时间 $O(m+n)$，额外空间 $O(1)$，其中 $m,n$ 是输入中的非零项数。若两表必须原样保留，就另建结果链，不能直接转移或释放输入项。

## 思考题

1. **一趟找倒数第 $k$ 个结点。** 若 $k\le 0$，返回不存在。两指针从首数据结点开始，让领先指针先走 $k$ 步；若走满前就遇到 `NULL`，则表太短。随后两指针同步前进，领先指针到 `NULL` 时，落后指针正指向答案。刚好 $k=n$ 时应返回首结点。时间 $O(n)$，不必先求长度。
2. **偶数长度时取第一个中间结点。** 空表返回不存在。其余情况快慢指针从首结点出发，仅当快指针还能走满两步时才同时推进（一快两步、一慢一步）。偶数表停在前一个中点，奇数表停在唯一中点。时间 $O(n)$，额外空间 $O(1)$。
3. **以给定 $x$ 划分单链表。** 要求 `< x` 在前且组内稳定。可用两条临时带头链，遍历时保存后继、摘下当前结点，按 `value < x` 的真假尾插到对应链，再把两链相接。这样两组都稳定，甚至比题设要求更强；空组也能借助头结点统一处理。时间 $O(n)$、辅助空间 $O(1)$，不改结点载荷或所有权。
4. **交换相邻的奇、偶位结点。** 对每对原位序 $(1,2),(3,4),\ldots$，令 `prev` 为它们之前的结点。记 `first = prev->next`、`second = first->next`；先让 `first->next` 指向 `second` 原后继，再令 `second->next` 指向 `first`、`prev->next` 指向 `second`，最后把 `prev` 移到 `first`。无完整一对时停止，奇数长度的尾项保留。时间 $O(n)$、辅助空间 $O(1)$。
5. **让值的奇偶与顺序表下标的奇偶一致。** 假设奇数与偶数一样多（因此长度为偶数），用两个下标从 0 和 1 开始各以步长 2 扫描，分别寻找偶下标上的奇数与奇下标上的偶数，找到一对就交换。当一边扫描完，另一边也必无错位项，因为两类错位个数相等。判断奇数用 `value % 2 != 0`，也能处理负奇数。空表已满足条件，算法不保证稳定；时间 $O(n)$、辅助空间 $O(1)$。
