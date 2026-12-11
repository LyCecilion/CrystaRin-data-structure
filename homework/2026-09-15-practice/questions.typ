#import "../typst-export/question.typ": question

= 2026 年 9 月 15 日 · 随堂练习

== 单项选择题（共 16 题）

#question(1, [在长度为 $n$ 的单链表 $L$ 中，指针 `p` 指向表中某个结点。删除 `p` 所指结点的时间复杂度是多少？],
  [$O\(1\)$],
  [$O\(log_2 n\)$],
  [$O\(n\)$],
  [$O\(n^2\)$],
)

#question(2, [在长度为 $n$ 的单链表 $L$ 中，指针 `p` 指向表中某个结点。查找 `p` 所指结点的后继结点，时间复杂度是多少？],
  [$O\(1\)$],
  [$O\(log_2 n\)$],
  [$O\(n\)$],
  [$O\(n^2\)$],
)

#question(3, [在长度为 $n$ 的单链表 $L$ 中，分别在表头和表尾插入结点。这两种操作各需多少时间？],
  [$O\(1\)\,O\(1\)$],
  [$O\(n\)\,O\(n\)$],
  [$O\(n\)\,O\(1\)$],
  [$O\(1\)\,O\(n\)$],
)

#question(4, [带头结点的非空单链表 $L$ 的头指针为 `h`。结点有 `data` 和 `next` 两个域，`next` 指向直接后继。指针 `p` 指向既不是首元结点也不是尾结点的某个数据结点。执行下列语句后，结果是什么？],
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

#question(6, [某循环单链表的长度为 $n$。从表中删除首元结点的时间复杂度可能达到 $O\(n\)$，该表可能采用哪种存储方式？],
  [只有尾指针，没有头结点],
  [只有头指针，没有头结点],
  [只有头指针，带头结点],
  [只有尾指针，带头结点],
)

#question(7, [某线性表采用带头结点的循环单链表存储，头指针为 `head`。若 `head->next->next == head`，表长可能是多少？],
  [0],
  [1],
  [2],
  [可能为 0 或 1],
)

#question(8, [在含 $n$ 个数据结点的单链表中查找值为 $x$ 的结点。已知查找成功，平均比较多少个结点？],
  [$n$],
  [$n\/2$],
  [$\(n - 1\)\/2$],
  [$\(n + 1\)\/2$],
)

#question(9, [访问单链表中第 $i$ 个数据结点的时间复杂度是多少？],
  [$O\(1\)$],
  [$O\(i\)$],
  [$O\(i - 1\)$],
  [$O\(n\)$],
)

#question(10, [在带头结点的单链表中，头指针为 `head`。要在表头插入 `p` 所指结点，应执行哪组语句？],
  stacked: true,
  [
    ```c
    p->next = head;
    p = head;
    ```
  ],
  [
    ```c
    p->next = head;
    head = p;
    ```
  ],
  [
    ```c
    p->next = head->next;
    head->next = p;
    ```
  ],
  [
    ```c
    head = p;
    p->next = head;
    ```
  ],
)

#question(11, [下列程序段的时间复杂度是多少？],
  body: [
    ```c
    int count = 0, i, j;
    for (i = 1; i * i <= n; i++)
    {
        for (j = 1; j <= i; j++)
        {
            count++;
        }
    }
    ```
  ],
  [$O\(log_2 n\)$],
  [$O\(n\)$],
  [$O\(n log_2 n\)$],
  [$O\(n^2\)$],
)

#question(12, [指针 `p`、`q` 分别指向单链表中两个相邻的结点，`q` 所指结点是 `p` 所指结点的直接后继。下列哪组语句能删除 `q` 所指结点？],
  stacked: true,
  [
    ```c
    p->next = q;
    free(q);
    ```
  ],
  [
    ```c
    p = q->next;
    free(q);
    ```
  ],
  [
    ```c
    q->next = p->next;
    free(q);
    ```
  ],
  [
    ```c
    p->next = q->next;
    free(q);
    ```
  ],
)

#question(13, [`head` 是带头结点的非空循环单链表的头指针。执行下列程序段后，结果是什么？],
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

#question(14, [把长度为 $n$ 的单链表接在长度为 $m$ 的单链表之后，时间复杂度是多少？],
  [$O\(1\)$],
  [$O\(n\)$],
  [$O\(m\)$],
  [$O\(m + n\)$],
)

#question(15, [创建一个含 $n$ 个结点的有序单链表，空间复杂度为 $O\(1\)$。时间复杂度是多少？],
  [$O\(n log_2 n\)$],
  [$O\(n^2\)$],
  [$O\(n\)$],
  [$O\(1\)$],
)

#question(16, [在单链表中，要把 `s` 所指结点插入到 `p` 所指结点之后，应执行哪组语句？],
  stacked: true,
  [
    ```c
    (*p).next = s;
    (*s).next = (*p).next;
    ```
  ],
  [
    ```c
    s->next = p + 1;
    p->next = s;
    ```
  ],
  [
    ```c
    s->next = p->next;
    p->next = s->next;
    ```
  ],
  [
    ```c
    s->next = p->next;
    p->next = s;
    ```
  ],
)
