# 2026-09-08 随堂练习

[作业目录](../README.md) · [答案与解析](answers.md)

本套共 6 道单选题，保留学习通原题号及选项顺序。

## 第 1 题

函数 2 的时间复杂度是多少？

```c
int f(int n)
{
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    return f(n / 2);
}
```

- A. $O(n)$
- B. $O(\log_2n)$
- C. $O(2^n)$
- D. $O(n^2)$

## 第 2 题

函数 2 的空间复杂度是多少？

```c
int f(int n)
{
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    return f(n / 2);
}
```

- A. $O(n)$
- B. $O(\log_2n)$
- C. $O(2^n)$
- D. $O(n^2)$

## 第 3 题

函数 3 的时间复杂度是多少？

```c
int f(int n)
{
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    return f(n - 1) + f(n - 2);
}
```

- A. $O(n)$
- B. $O(\log_2 n)$
- C. $O(n^2)$
- D. $O(2^n)$

## 第 4 题

函数 3 的空间复杂度是多少？

```c
int f(int n)
{
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    return f(n - 1) + f(n - 2);
}
```

- A. $O(n)$
- B. $O(2^n)$
- C. $O(\log_2n)$
- D. $O(n^2)$

## 第 5 题

函数 4 的空间复杂度是多少？

```c
int f(int n)
{
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    return f(n / 2) + f(n / 2);
}
```

- A. $O(n)$
- B. $O(2^n)$
- C. $O(\log_2n)$
- D. $O(n^2)$

## 第 6 题

函数 4 的时间复杂度是多少？

```c
int f(int n)
{
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    return f(n / 2) + f(n / 2);
}
```

- A. $O(n)$
- B. $O(n^2)$
- C. $O(\log_2n)$
- D. $O(2^n)$
