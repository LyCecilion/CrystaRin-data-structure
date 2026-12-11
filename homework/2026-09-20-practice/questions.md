# 2026-09-20 随堂练习

[作业目录](../README.md) · [答案与解析](answers.md)

本套共 10 道单选题，保留学习通原题号及选项顺序。第 7 题缺少原选项，可先跳过。

## 第 1 题

在带头结点的循环双链表 $L$ 中，结点有 `prior`、`data`、`next` 三个域。指针 `p` 指向要删除的数据结点。下列哪组语句能正确删除该结点？（2016 年 408）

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

## 第 2 题

在循环双链表中，`p` 指向一个已有结点，`q` 指向一个尚未入链的新结点。下列哪组语句能把 `q` 所指结点插到 `p` 所指结点之后？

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

## 第 3 题

在以 `h` 为头指针的循环双链表中，`p` 指向一个数据结点。下列哪个条件表明 `p` 所指结点是尾结点？

- A. `p == h`
- B. `h->next == p`
- C. `p->prior == h`
- D. `p->next == h`

## 第 4 题

设 `p` 指向循环双链表中的某个结点，该结点的两个指针域为 `p->prior` 和 `p->next`。下列哪个表达式一定也指向该结点？

- A. `p->prior`
- B. `p->next`
- C. `p->prior->prior`
- D. `p->prior->next`

## 第 5 题

在循环双链表中，`p` 指向一个已有结点，`q` 指向一个尚未入链的新结点。下列哪组语句能把 `q` 所指结点插到 `p` 所指结点之前？

- A.
  ```text
  p->prior = q;
  q->next = p;
  p->prior->next = q;
  q->prior = q;
  ```
- B.
  ```text
  p->prior = q;
  p->prior->next = q;
  q->next = p;
  q->prior = p->prior;
  ```
- C.
  ```text
  q->next = p;
  q->prior = p->prior;
  p->prior->next = q;
  p->prior = q;
  ```
- D.
  ```text
  q->prior = p->prior;
  q->next = p;
  p->prior = q;
  p->prior = q;
  ```

## 第 6 题

设非负整数 $n$ 为问题规模。下列程序片段的时间复杂度是多少？（2011 年 408）

```text
x = 2;
while (x < n / 2) {
    x = 2 * x;
}
```

- A. $O(\log_2 n)$
- B. $O(n)$
- C. $O(n\log_2 n)$
- D. $O(n^2)$

## 第 7 题

下列程序片段的时间复杂度是多少？（2014 年 408）

```text
count = 0;
for (k = 1; k <= n; k = k * 2) {
    for (j = 1; j <= n; j + 1) {
        count++;
    }
}
```

> **缺选项：** 导出稿只保留了四个选项的标签。程序片段保留导出稿的 `j + 1` 写法。

- A. （缺原选项内容）
- B. （缺原选项内容）
- C. （缺原选项内容）
- D. （缺原选项内容）

## 第 8 题

两个升序链表的长度分别为 $m$ 和 $n$。将它们合并成一个长度为 $m+n$ 的降序链表，最坏情况下的时间复杂度是多少？（2013 年 408）

- A. $O(n)$
- B. $O(mn)$
- C. $O(\min(m,n))$
- D. $O(\max(m,n))$

## 第 9 题

下列算法用于计算非负整数 $n$ 的阶乘。它的时间复杂度是多少？（2012 年 408）

```text
int fact(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * fact(n - 1);
}
```

- A. $O(\log_2 n)$
- B. $O(n)$
- C. $O(n\log_2 n)$
- D. $O(n^2)$

## 第 10 题

若线性表经常在表头或表尾插入、删除元素，下列哪种存储结构更合适？

- A. 无头结点的双链表
- B. 带尾指针的循环单链表
- C. 无头结点的单链表
- D. 由头指针表示的循环双链表
