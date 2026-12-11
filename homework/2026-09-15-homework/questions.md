# 2026-09-15 课后作业

[作业目录](../README.md) · [答案与解析](answers.md)

本套共 21 道单选题，保留学习通原题号及选项顺序。部分题目缺少选项内容，已在题内标出。

## 第 1 题

下列程序段的时间复杂度是多少？（2022 年 408）

```text
sum = 0;
for (i = 1; i < n; i *= 2) {
    for (j = 0; j < i; j++) {
        sum++;
    }
}
```

- A. $O(\log n)$
- B. $O(n)$
- C. $O(n\log n)$
- D. $O(n^2)$

## 第 2 题

某单链表的头指针为 `head`。指针 `p` 指向表中一个结点，且 `p->next == NULL`。执行哪条语句可以把该表改为循环单链表？

- A. `p->next = head;`
- B. `p->next = head->next;`
- C. `p->next = NULL;`
- D. `head->next = p;`

## 第 3 题

在长度为 $n$ 的单链表 $L$ 中，指针 `p` 指向表中某个结点。删除 `p` 所指结点的直接前驱，时间复杂度是多少？

- A. $O(1)$
- B. $O(n)$
- C. $O(n^2)$
- D. $O(\log n)$

## 第 4 题

在单链表中增设头结点，主要目的是什么？

- A. 使单链表至少有一个结点
- B. 标识首元结点的位置
- C. 方便运算的实现
- D. 说明单链表是线性表的链式存储

## 第 5 题

`h` 指向带头结点的非空循环单链表。结点有 `data` 和 `next` 两个域，`next` 指向直接后继；`p` 是尾指针，`q` 是临时指针。下列哪组语句能正确删除第一个元素？（2021 年 408）

- A.
  ```text
  h->next = h->next->next;
  q = h->next;
  free(q);
  ```
- B.
  ```text
  q = h->next;
  h->next = h->next->next;
  free(q);
  ```
- C.
  ```text
  q = h->next;
  h->next = q->next;
  if (p != q) {
      p = h;
  }
  free(q);
  ```
- D.
  ```text
  q = h->next;
  h->next = q->next;
  if (p == q) {
      p = h;
  }
  free(q);
  ```

## 第 6 题

`head` 是带头结点的非空循环单链表的头指针。执行下列程序段后，结果是什么？

```text
p = head;
while (p->next->next != head) {
    p = p->next;
}
p->next = head;
```

- A. `p->next` 指向尾结点
- B. `head` 指向尾结点
- C. 删除原尾结点之前的结点
- D. 删除原尾结点

## 第 7 题

在空间复杂度为 $O(1)$ 的前提下，创建一个含 $n$ 个结点的有序单链表，时间复杂度是多少？

> **缺选项：** 部分选项内容未随原题导出。

- A. $O(1)$
- B. $O(n)$
- C. （未导出）
- D. （未导出）

## 第 8 题

双链表结点的 `llink` 和 `rlink` 分别指向直接前驱和直接后继。指针 `p` 指向表中一个结点。要在该结点之前插入 `q` 所指结点，应执行哪组语句？

- A.
  ```text
  p->llink = q;
  q->rlink = p;
  p->llink->rlink = q;
  q->llink = p->llink;
  ```
- B.
  ```text
  q->llink = p->llink;
  p->llink->rlink = q;
  q->rlink = p;
  p->llink = q->rlink;
  ```
- C.
  ```text
  q->rlink = p;
  p->rlink = q;
  p->llink->rlink = q;
  q->rlink = p;
  ```
- D.
  ```text
  p->llink->rlink = q;
  q->rlink = p;
  q->llink = p->llink;
  p->llink = q;
  ```

## 第 9 题

指针 `p` 指向循环双链表中的某个结点，其指针域 `prior` 和 `next` 分别指向直接前驱和直接后继。下列哪个表达式总是指向 `p` 所指结点？

- A. `p->prior`
- B. `p->next`
- C. `p->prior->prior`
- D. `p->prior->next`

## 第 10 题

在长度为 $n$（$n\ge 1$）的双链表 $L$ 中，在 `p` 所指结点之前插入一个新结点，时间复杂度是多少？

> **缺选项：** 部分选项内容未随原题导出。

- A. $O(n)$
- B. $O(1)$
- C. （未导出）
- D. （未导出）

## 第 11 题

带头结点的循环双链表 $L$ 中，结点有 `prior`、`data` 和 `next` 三个域。指针 `p` 指向要删除的数据结点。下列哪组语句能正确删除它？（2016 年 408）

- A.
  ```text
  p->next->prior = p->prior;
  p->prior->next = p->prior;
  free(p);
  ```
- B.
  ```text
  p->next->prior = p->next;
  p->prior->next = p->next;
  free(p);
  ```
- C.
  ```text
  p->next->prior = p->next;
  p->prior->next = p->prior;
  free(p);
  ```
- D.
  ```text
  p->next->prior = p->prior;
  p->prior->next = p->next;
  free(p);
  ```

## 第 12 题

在循环双链表中，要在 `p` 所指结点之后插入 `q` 所指的新结点，应执行哪组语句？

- A.
  ```text
  p->next = q;
  q->prior = p;
  p->next->prior = q;
  q->next = p;
  ```
- B.
  ```text
  p->next = q;
  p->next->prior = q;
  q->prior = p;
  q->next = p->next;
  ```
- C.
  ```text
  q->prior = p;
  q->next = p->next;
  p->next = q;
  p->next->prior = q;
  ```
- D.
  ```text
  q->prior = p;
  q->next = p->next;
  p->next->prior = q;
  p->next = q;
  ```

## 第 13 题

在长度为 $n$ 的单链表 $L$ 中，指针 `p` 指向表中某个结点。删除 `p` 所指结点的时间复杂度是多少？

- A. $O(1)$
- B. $O(\log n)$
- C. $O(n)$
- D. $O(n^2)$

## 第 14 题

`h` 指向带头结点的非空循环单链表。结点有 `data` 和 `next` 两个域，`next` 指向直接后继；`p` 是尾指针，`q` 是临时指针。下列哪组语句能正确删除第一个元素？（2021 年 408）

- A.
  ```text
  h->next = h->next->next;
  q = h->next;
  free(q);
  ```
- B.
  ```text
  q = h->next;
  h->next = h->next->next;
  q = h->next;
  ```
- C.
  ```text
  q = h->next;
  h->next = q->next;
  if (p != q) {
      p = h;
  }
  free(q);
  ```
- D.
  ```text
  q = h->next;
  h->next = q->next;
  if (p == q) {
      p = h;
  }
  free(q);
  ```

## 第 15 题

带头结点的非空单链表 $L$ 的头指针为 `h`。结点有 `data` 和 `next` 两个域，`next` 指向直接后继。指针 `p` 指向既不是首元结点也不是尾结点的某个数据结点。执行下列语句后，结果是什么？（2024 年 408）

```text
q = p->next;
p->next = q->next;
q->next = h->next;
h->next = q;
```

- A. 在 `p` 所指结点之后插入 `q` 所指结点
- B. 在 `q` 所指结点之后插入 `p` 所指结点
- C. 将 `p` 所指结点移到 $L$ 的头结点之后
- D. 将 `q` 所指结点移到 $L$ 的头结点之后

## 第 16 题

循环链表的主要优点是什么？

- A. 不需要头指针
- B. 删除结点之后能保证链表不断开
- C. 已知某个结点的位置后，很容易找到它的直接前驱
- D. 从表中任一结点出发都能遍历整个链表

## 第 17 题

某循环单链表的长度为 $n$。从表中删除首元结点的时间复杂度可能达到 $O(n)$，该表可能采用哪种存储方式？

- A. 只有尾指针，没有头结点
- B. 只有头指针，没有头结点
- C. 只有头指针，带头结点
- D. 只有尾指针，带头结点

## 第 18 题

某循环单链表带头结点，用头指针 `head` 表示。指针 `p` 指向其中某个结点。下列哪项可用于判断 `p` 所指结点是尾结点？

- A. `p == NULL`
- B. `p->next == head`
- C. `p->next->next == head`
- D. `p->next == NULL`

## 第 19 题

某线性表经常在表头或表尾插入元素。下列哪种存储结构更适合？

- A. 无头结点的双链表
- B. 带尾指针的循环链表
- C. 无头结点的单链表
- D. 带头指针的循环链表

## 第 20 题

链式存储结构用什么表示数据元素之间的逻辑关系？

- A. 线性结构
- B. 非线性结构
- C. 存储位置
- D. 指针

## 第 21 题

若某线性表最常用的操作是在表头和表尾插入元素，下列哪种存储结构最节省时间？（2025 年 408）

- A. 单链表
- B. 仅有头指针的循环单链表
- C. 双链表
- D. 仅有尾指针的循环双链表
