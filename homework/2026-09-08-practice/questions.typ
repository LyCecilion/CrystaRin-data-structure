#import "../typst-export/question.typ": question

= 2026 年 9 月 8 日 · 随堂练习

== 单项选择题（共 6 题）

#question(1, [函数 2 的时间复杂度是多少？],
  body: [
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
  ],
  [$O\(n\)$],
  [$O\(log_2 n\)$],
  [$O\(2^n\)$],
  [$O\(n^2\)$],
)

#question(2, [函数 2 的空间复杂度是多少？],
  body: [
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
  ],
  [$O\(n\)$],
  [$O\(log_2 n\)$],
  [$O\(2^n\)$],
  [$O\(n^2\)$],
)

#question(3, [函数 3 的时间复杂度是多少？],
  body: [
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
  ],
  [$O\(n\)$],
  [$O\(log_2 n\)$],
  [$O\(n^2\)$],
  [$O\(2^n\)$],
)

#question(4, [函数 3 的空间复杂度是多少？],
  body: [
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
  ],
  [$O\(n\)$],
  [$O\(2^n\)$],
  [$O\(log_2 n\)$],
  [$O\(n^2\)$],
)

#question(5, [函数 4 的空间复杂度是多少？],
  body: [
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
  ],
  [$O\(n\)$],
  [$O\(2^n\)$],
  [$O\(log_2 n\)$],
  [$O\(n^2\)$],
)

#question(6, [函数 4 的时间复杂度是多少？],
  body: [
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
  ],
  [$O\(n\)$],
  [$O\(n^2\)$],
  [$O\(log_2 n\)$],
  [$O\(2^n\)$],
)
