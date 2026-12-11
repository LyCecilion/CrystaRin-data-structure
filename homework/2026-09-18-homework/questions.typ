#import "../typst-export/question.typ": question

= 2026 年 9 月 18 日 · 课后作业

== 单项选择题（共 21 题）

#question(1, [下列程序段的时间复杂度是多少？],
  body: [
    ```c
    sum = 0;
    for (i = 1; i < n; i *= 2)
    {
        for (j = 0; j < i; j++)
        {
            sum++;
        }
    }
    ```
  ],
  [$O\(log n\)$],
  [$O\(n\)$],
  [$O\(n log n\)$],
  [$O\(n^2\)$],
)

#question(2, [某单链表的头指针为 `head`。指针 `p` 指向表中一个结点，且 `p->next == NULL`。执行哪条语句可以把该表改为循环单链表？],
  [`p->next = head;`],
  [`p->next = head->next;`],
  [`p->next = NULL;`],
  [`head->next = p;`],
)

#question(3, [在长度为 $n$ 的单链表 $L$ 中，指针 `p` 指向表中某个结点。删除 `p` 所指结点的直接前驱，时间复杂度是多少？],
  [$O\(1\)$],
  [$O\(n\)$],
  [$O\(n^2\)$],
  [$O\(log n\)$],
)

#question(4, [在单链表中增设头结点，主要目的是什么？],
  [使单链表至少有一个结点],
  [标识首元结点的位置],
  [方便运算的实现],
  [说明单链表是线性表的链式存储],
)

#question(5, [`h` 指向带头结点的非空循环单链表。结点有 `data` 和 `next` 两个域，`next` 指向直接后继；`p` 是尾指针，`q` 是临时指针。下列哪组语句能正确删除第一个元素？],
  stacked: true,
  [
    ```c
    h->next = h->next->next;
    q = h->next;
    free(q);
    ```
  ],
  [
    ```c
    q = h->next;
    h->next = h->next->next;
    free(q);
    ```
  ],
  [
    ```c
    q = h->next;
    h->next = q->next;
    if (p != q)
    {
        p = h;
    }
    free(q);
    ```
  ],
  [
    ```c
    q = h->next;
    h->next = q->next;
    if (p == q)
    {
        p = h;
    }
    free(q);
    ```
  ],
)

#question(6, [`head` 是带头结点的非空循环单链表的头指针。执行下列程序段后，结果是什么？],
  body: [
    ```c
    p = head;
    while (p->next->next != head)
    {
        p = p->next;
    }
    p->next = head;
    ```
  ],
  [`p->next` 指向尾结点],
  [`head` 指向尾结点],
  [删除原尾结点之前的结点],
  [删除原尾结点],
)

#question(7, [在空间复杂度为 $O\(1\)$ 的前提下，创建一个含 $n$ 个结点的有序单链表，时间复杂度是多少？],
  [$O\(1\)$],
  [$O\(n\)$],
  [$O\(n^2\)$],
  [$O\(n log_2 n\)$],
)

#question(8, [双链表结点的 `llink` 和 `rlink` 分别指向直接前驱和直接后继。指针 `p` 指向表中一个结点。要在该结点之前插入 `q` 所指结点，应执行哪组语句？],
  stacked: true,
  [
    ```c
    p->llink = q;
    q->rlink = p;
    p->llink->rlink = q;
    q->llink = p->llink;
    ```
  ],
  [
    ```c
    q->llink = p->llink;
    p->llink->rlink = q;
    q->rlink = p;
    p->llink = q->rlink;
    ```
  ],
  [
    ```c
    q->rlink = p;
    p->rlink = q;
    p->llink->rlink = q;
    q->rlink = p;
    ```
  ],
  [
    ```c
    p->llink->rlink = q;
    q->rlink = p;
    q->llink = p->llink;
    p->llink = q;
    ```
  ],
)

#question(9, [指针 `p` 指向循环双链表中的某个结点，其指针域 `prior` 和 `next` 分别指向直接前驱和直接后继。下列哪个表达式总是指向 `p` 所指结点？],
  [`p->prior`],
  [`p->next`],
  [`p->prior->prior`],
  [`p->prior->next`],
)

#question(10, [在长度为 $n$（$n gt.eq 1$）的双链表 $L$ 中，在 `p` 所指结点之前插入一个新结点，时间复杂度是多少？],
  [$O\(n\)$],
  [$O\(1\)$],
  [$O\(log_2 n\)$],
  [$O\(n^2\)$],
)

#question(11, [带头结点的循环双链表 $L$ 中，结点有 `prior`、`data` 和 `next` 三个域。指针 `p` 指向要删除的数据结点。下列哪组语句能正确删除它？],
  stacked: true,
  [
    ```c
    p->next->prior = p->prior;
    p->prior->next = p->prior;
    free(p);
    ```
  ],
  [
    ```c
    p->next->prior = p->next;
    p->prior->next = p->next;
    free(p);
    ```
  ],
  [
    ```c
    p->next->prior = p->next;
    p->prior->next = p->prior;
    free(p);
    ```
  ],
  [
    ```c
    p->next->prior = p->prior;
    p->prior->next = p->next;
    free(p);
    ```
  ],
)

#question(12, [在循环双链表中，要在 `p` 所指结点之后插入 `q` 所指的新结点，应执行哪组语句？],
  stacked: true,
  [
    ```c
    p->next = q;
    q->prior = p;
    p->next->prior = q;
    q->next = p;
    ```
  ],
  [
    ```c
    p->next = q;
    p->next->prior = q;
    q->prior = p;
    q->next = p->next;
    ```
  ],
  [
    ```c
    q->prior = p;
    q->next = p->next;
    p->next = q;
    p->next->prior = q;
    ```
  ],
  [
    ```c
    q->prior = p;
    q->next = p->next;
    p->next->prior = q;
    p->next = q;
    ```
  ],
)

#question(13, [在长度为 $n$ 的单链表 $L$ 中，指针 `p` 指向表中某个结点。删除 `p` 所指结点的时间复杂度是多少？],
  [$O\(1\)$],
  [$O\(log n\)$],
  [$O\(n\)$],
  [$O\(n^2\)$],
)

#question(14, [`h` 指向带头结点的非空循环单链表。结点有 `data` 和 `next` 两个域，`next` 指向直接后继；`p` 是尾指针，`q` 是临时指针。下列哪组语句能正确删除第一个元素？],
  stacked: true,
  [
    ```c
    h->next = h->next->next;
    q = h->next;
    free(q);
    ```
  ],
  [
    ```c
    q = h->next;
    h->next = h->next->next;
    q = h->next;
    ```
  ],
  [
    ```c
    q = h->next;
    h->next = q->next;
    if (p != q)
    {
        p = h;
    }
    free(q);
    ```
  ],
  [
    ```c
    q = h->next;
    h->next = q->next;
    if (p == q)
    {
        p = h;
    }
    free(q);
    ```
  ],
)

#question(15, [带头结点的非空单链表 $L$ 的头指针为 `h`。结点有 `data` 和 `next` 两个域，`next` 指向直接后继。指针 `p` 指向既不是首元结点也不是尾结点的某个数据结点。执行下列语句后，结果是什么？],
  body: [
    ```c
    q = p->next;
    p->next = q->next;
    q->next = h->next;
    h->next = q;
    ```
  ],
  [在 `p` 所指结点之后插入 `q` 所指结点],
  [在 `q` 所指结点之后插入 `p` 所指结点],
  [将 `p` 所指结点移到 $L$ 的头结点之后],
  [将 `q` 所指结点移到 $L$ 的头结点之后],
)

#question(16, [循环链表的主要优点是什么？],
  [不需要头指针],
  [删除结点之后能保证链表不断开],
  [已知某个结点的位置后，很容易找到它的直接前驱],
  [从表中任一结点出发都能遍历整个链表],
)

#question(17, [某循环单链表的长度为 $n$。从表中删除首元结点的时间复杂度可能达到 $O\(n\)$，该表可能采用哪种存储方式？],
  [只有尾指针，没有头结点],
  [只有头指针，没有头结点],
  [只有头指针，带头结点],
  [只有尾指针，带头结点],
)

#question(18, [某循环单链表带头结点，用头指针 `head` 表示。指针 `p` 指向其中某个结点。下列哪项可用于判断 `p` 所指结点是尾结点？],
  [`p == NULL`],
  [`p->next == head`],
  [`p->next->next == head`],
  [`p->next == NULL`],
)

#question(19, [某线性表经常在表头或表尾插入元素。下列哪种存储结构更适合？],
  [无头结点的双链表],
  [带尾指针的循环链表],
  [无头结点的单链表],
  [带头指针的循环链表],
)

#question(20, [链式存储结构用什么表示数据元素之间的逻辑关系？],
  [线性结构],
  [非线性结构],
  [存储位置],
  [指针],
)

#question(21, [若某线性表最常用的操作是在表头和表尾插入元素，下列哪种存储结构最节省时间？],
  [单链表],
  [仅有头指针的循环单链表],
  [双链表],
  [仅有尾指针的循环双链表],
)
