#import "../typst-export/question.typ": question

= 2026 年 9 月 20 日 · 随堂练习

== 单项选择题（共 10 题）

#question(1, [在带头结点的循环双链表 $L$ 中，结点有 `prior`、`data`、`next` 三个域。指针 `p` 指向要删除的数据结点。下列哪组语句能正确删除该结点？],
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

#question(2, [在循环双链表中，`p` 指向一个已有结点，`q` 指向一个尚未入链的新结点。下列哪组语句能把 `q` 所指结点插到 `p` 所指结点之后？],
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

#question(3, [在以 `h` 为头指针的循环双链表中，`p` 指向一个数据结点。下列哪个条件表明 `p` 所指结点是尾结点？],
  [`p == h`],
  [`h->next == p`],
  [`p->prior == h`],
  [`p->next == h`],
)

#question(4, [设 `p` 指向循环双链表中的某个结点，该结点的两个指针域为 `p->prior` 和 `p->next`。下列哪个表达式一定也指向该结点？],
  [`p->prior`],
  [`p->next`],
  [`p->prior->prior`],
  [`p->prior->next`],
)

#question(5, [在循环双链表中，`p` 指向一个已有结点，`q` 指向一个尚未入链的新结点。下列哪组语句能把 `q` 所指结点插到 `p` 所指结点之前？],
  stacked: true,
  [
    ```c
    p->prior = q;
    q->next = p;
    p->prior->next = q;
    q->prior = q;
    ```
  ],
  [
    ```c
    p->prior = q;
    p->prior->next = q;
    q->next = p;
    q->prior = p->prior;
    ```
  ],
  [
    ```c
    q->next = p;
    q->prior = p->prior;
    p->prior->next = q;
    p->prior = q;
    ```
  ],
  [
    ```c
    q->prior = p->prior;
    q->next = p;
    p->prior = q;
    p->prior = q;
    ```
  ],
)

#question(6, [设非负整数 $n$ 为问题规模。下列程序片段的时间复杂度是多少？],
  body: [
    ```c
    x = 2;
    while (x < n / 2)
    {
        x = 2 * x;
    }
    ```
  ],
  [$O\(log_2 n\)$],
  [$O\(n\)$],
  [$O\(n log_2 n\)$],
  [$O\(n^2\)$],
)

#question(7, [下列程序片段的时间复杂度是多少？],
  body: [
    ```c
    count = 0;
    for (k = 1; k <= n; k = k * 2)
    {
        for (j = 1; j <= n; j + 1)
        {
            count++;
        }
    }
    ```
  ],
  [$O\(n^2\)$],
  [$O\(n log_2 n\)$],
  [$O\(log_2 n\)$],
  [$O\(n^(log_2 n)\)$],
)

#question(8, [两个升序链表的长度分别为 $m$ 和 $n$。将它们合并成一个长度为 $m + n$ 的降序链表，最坏情况下的时间复杂度是多少？],
  [$O\(n\)$],
  [$O\(m n\)$],
  [$O\(min\(m\,n\)\)$],
  [$O\(max\(m\,n\)\)$],
)

#question(9, [下列算法用于计算非负整数 $n$ 的阶乘。它的时间复杂度是多少？],
  body: [
    ```c
    int fact(int n)
    {
        if (n <= 1)
        {
            return 1;
        }
        return n * fact(n - 1);
    }
    ```
  ],
  [$O\(log_2 n\)$],
  [$O\(n\)$],
  [$O\(n log_2 n\)$],
  [$O\(n^2\)$],
)

#question(10, [若线性表经常在表头或表尾插入、删除元素，下列哪种存储结构更合适？],
  [无头结点的双链表],
  [带尾指针的循环单链表],
  [无头结点的单链表],
  [由头指针表示的循环双链表],
)
