#include <assert.h>

static void assert_seq_stack_values(const SeqStack *stack, const int *expected, int count)
{
    assert(seq_length(stack) == count);
    for (int i = 0; i < count; ++i)
    {
        assert(stack->data[i] == expected[i]);
    }
}

static void test_seq_stack(void)
{
    SeqStack stack;
    seq_init(&stack);
    assert(seq_empty(&stack));
    assert(seq_length(&stack) == 0);

    int value = 97;
    assert(!seq_pop(&stack, &value));
    assert(value == 97);
    assert(!seq_peek(&stack, &value));
    assert(value == 97);
    assert(seq_empty(&stack));

    assert(seq_push(&stack, 4));
    assert(seq_push(&stack, 7));
    assert(seq_push(&stack, 9));
    assert(!seq_empty(&stack));
    assert(seq_length(&stack) == 3);
    assert_seq_stack_values(&stack, (const int[]){4, 7, 9}, 3);

    assert(seq_peek(&stack, &value) && value == 9);
    assert(seq_length(&stack) == 3);
    assert(seq_pop(&stack, &value) && value == 9);
    assert(seq_pop(&stack, &value) && value == 7);
    assert(seq_length(&stack) == 1);
    assert(seq_peek(&stack, &value) && value == 4);
    assert(seq_pop(&stack, &value) && value == 4);
    assert(seq_empty(&stack));
    assert(!seq_pop(&stack, &value));
    assert(value == 4);
}

static void test_seq_stack_full(void)
{
    SeqStack stack;
    seq_init(&stack);
    for (int i = 0; i < SEQ_CAPACITY; ++i)
    {
        assert(seq_push(&stack, i));
    }
    assert(seq_length(&stack) == SEQ_CAPACITY);

    int value = 97;
    assert(!seq_push(&stack, 12345));
    assert(seq_length(&stack) == SEQ_CAPACITY);
    assert(seq_peek(&stack, &value) && value == SEQ_CAPACITY - 1);

    for (int i = SEQ_CAPACITY - 1; i >= 0; --i)
    {
        assert(seq_pop(&stack, &value));
        assert(value == i);
    }
    assert(seq_empty(&stack));

    seq_init(&stack);
    assert(seq_empty(&stack));
    assert(seq_length(&stack) == 0);
    assert(seq_push(&stack, 42));
    assert(seq_pop(&stack, &value) && value == 42);
}

static void test_shared_stack(void)
{
    SharedStack stack;
    shared_init(&stack);
    assert(shared_empty_left(&stack));
    assert(shared_empty_right(&stack));
    assert(shared_length_left(&stack) == 0);
    assert(shared_length_right(&stack) == 0);

    int value = 97;
    assert(!shared_pop_left(&stack, &value));
    assert(!shared_pop_right(&stack, &value));
    assert(!shared_peek_left(&stack, &value));
    assert(!shared_peek_right(&stack, &value));
    assert(value == 97);

    assert(shared_push_left(&stack, 4));
    assert(shared_push_left(&stack, 7));
    assert(shared_push_right(&stack, 9));
    assert(shared_length_left(&stack) == 2);
    assert(shared_length_right(&stack) == 1);
    assert(shared_peek_left(&stack, &value) && value == 7);
    assert(shared_peek_right(&stack, &value) && value == 9);
}

static void test_shared_stack_interleave(void)
{
    SharedStack stack;
    shared_init(&stack);

    int value;
    /* Fill left until only one slot remains, then take the last slot from the right. */
    for (int i = 0; i < SHARED_CAPACITY - 1; ++i)
    {
        assert(shared_push_left(&stack, i));
    }
    assert(shared_push_right(&stack, 900));
    assert(!shared_push_left(&stack, 1));
    assert(!shared_push_right(&stack, 2));
    assert(shared_length_left(&stack) == SHARED_CAPACITY - 1);
    assert(shared_length_right(&stack) == 1);

    /* Failed pushes must not disturb either side. */
    assert(shared_peek_right(&stack, &value) && value == 900);
    assert(shared_peek_left(&stack, &value) && value == SHARED_CAPACITY - 2);

    /* Interleaved pops release space usable by either side. */
    assert(shared_pop_left(&stack, &value) && value == SHARED_CAPACITY - 2);
    assert(shared_push_right(&stack, 901));
    assert(shared_pop_right(&stack, &value) && value == 901);
    assert(shared_pop_right(&stack, &value) && value == 900);
    assert(shared_empty_right(&stack));
    assert(!shared_pop_right(&stack, &value));
    assert(shared_length_left(&stack) == SHARED_CAPACITY - 2);

    for (int i = SHARED_CAPACITY - 3; i >= 0; --i)
    {
        assert(shared_pop_left(&stack, &value));
        assert(value == i);
    }
    assert(shared_empty_left(&stack));
}

static void test_shared_stack_full_from_right(void)
{
    SharedStack stack;
    shared_init(&stack);
    /* Fill entirely from the right: left stays empty and functional after pops. */
    for (int i = 0; i < SHARED_CAPACITY; ++i)
    {
        assert(shared_push_right(&stack, i));
    }
    assert(shared_length_right(&stack) == SHARED_CAPACITY);
    assert(shared_empty_left(&stack));
    assert(!shared_push_left(&stack, 1));

    int value;
    assert(shared_pop_right(&stack, &value) && value == SHARED_CAPACITY - 1);
    assert(shared_push_left(&stack, 5));
    assert(shared_peek_left(&stack, &value) && value == 5);
    assert(!shared_push_left(&stack, 6));
    assert(!shared_push_right(&stack, 6));
    assert(shared_pop_left(&stack, &value) && value == 5);
    assert(shared_push_right(&stack, 6));
    assert(shared_pop_right(&stack, &value) && value == 6);
}

static void test_link_stack_sentinel(void)
{
    LinkNode sentinel = {.value = 41, .next = NULL};
    link_init(&sentinel);
    assert(link_empty(&sentinel));
    assert(link_length(&sentinel) == 0);

    int value = 97;
    assert(!link_pop(&sentinel, &value));
    assert(!link_peek(&sentinel, &value));
    assert(value == 97);

    assert(link_push(&sentinel, 4));
    assert(link_push(&sentinel, 7));
    assert(link_push(&sentinel, 9));
    assert(!link_empty(&sentinel));
    assert(link_length(&sentinel) == 3);

    assert(link_peek(&sentinel, &value) && value == 9);
    assert(link_length(&sentinel) == 3);
    assert(link_pop(&sentinel, &value) && value == 9);
    assert(link_pop(&sentinel, &value) && value == 7);
    assert(link_length(&sentinel) == 1);

    link_clear(&sentinel);
    assert(link_empty(&sentinel));
    assert(link_length(&sentinel) == 0);
    assert(sentinel.next == NULL);
    assert(!link_pop(&sentinel, &value));
    assert(value == 7);

    assert(link_push(&sentinel, 5));
    assert(link_push(&sentinel, 6));
    link_clear(&sentinel);
    assert(link_empty(&sentinel));
    assert(link_push(&sentinel, 8));
    assert(link_pop(&sentinel, &value) && value == 8);
    link_clear(&sentinel);
}

static void test_link_stack_bare(void)
{
    LinkNode *top;
    bare_init(&top);
    assert(bare_empty(top));
    assert(bare_length(top) == 0);

    int value = 97;
    assert(!bare_pop(&top, &value));
    assert(!bare_peek(top, &value));
    assert(value == 97);

    assert(bare_push(&top, 4));
    assert(bare_push(&top, 7));
    assert(bare_push(&top, 9));
    assert(!bare_empty(top));
    assert(bare_length(top) == 3);

    assert(bare_peek(top, &value) && value == 9);
    assert(bare_length(top) == 3);
    assert(bare_pop(&top, &value) && value == 9);
    assert(bare_pop(&top, &value) && value == 7);
    assert(bare_pop(&top, &value) && value == 4);
    assert(bare_empty(top));
    assert(top == NULL);

    assert(bare_push(&top, 5));
    assert(bare_push(&top, 6));
    bare_clear(&top);
    assert(bare_empty(top));
    assert(top == NULL);
    assert(bare_length(top) == 0);
    assert(!bare_pop(&top, &value));
}

static void test_stacks(void)
{
    test_seq_stack();
    test_seq_stack_full();
    test_shared_stack();
    test_shared_stack_interleave();
    test_shared_stack_full_from_right();
    test_link_stack_sentinel();
    test_link_stack_bare();
}

#include <assert.h>

static void assert_ring_values(RingQueue *queue, const int *expected, int count)
{
    int value;
    assert(ring_length(queue) == count);
    for (int i = 0; i < count; ++i)
    {
        assert(ring_dequeue(queue, &value));
        assert(value == expected[i]);
    }
    assert(ring_empty(queue));
}

static void test_ring_queue(void)
{
    RingQueue queue;
    ring_init(&queue);
    int value = 97;

    /* 空队边界：出队、取队头失败且不写输出参数 */
    assert(ring_empty(&queue));
    assert(ring_length(&queue) == 0);
    assert(!ring_dequeue(&queue, &value));
    assert(value == 97);
    assert(!ring_front(&queue, &value));
    assert(value == 97);

    /* 填满到 RING_CAPACITY - 1，再入队失败且队列不变 */
    for (int i = 0; i < RING_CAPACITY - 1; ++i)
    {
        assert(ring_enqueue(&queue, i + 1));
    }
    assert(ring_length(&queue) == RING_CAPACITY - 1);
    assert(!ring_enqueue(&queue, 99));
    assert(ring_length(&queue) == RING_CAPACITY - 1);

    /* 出队顺序先进先出；取队头不弹出 */
    assert(ring_front(&queue, &value) && value == 1);
    assert(ring_length(&queue) == RING_CAPACITY - 1);
    assert(ring_dequeue(&queue, &value) && value == 1);
    assert(ring_front(&queue, &value) && value == 2);

    /* 环绕：出队让出前部单元后，rear 绕回下标 0 复用 */
    assert(ring_dequeue(&queue, &value) && value == 2);
    assert(ring_enqueue(&queue, 50));
    assert(ring_enqueue(&queue, 60));
    assert(!ring_enqueue(&queue, 99));
    assert_ring_values(&queue, (const int[]){3, 4, 5, 50, 60}, RING_CAPACITY - 1);

    /* 反复环绕复用：多轮进出后下标跨环，顺序仍然正确 */
    for (int round = 0; round < 3; ++round)
    {
        assert(ring_enqueue(&queue, 10 + round));
        assert(ring_enqueue(&queue, 20 + round));
        assert(ring_dequeue(&queue, &value) && value == 10 + round);
        assert(ring_dequeue(&queue, &value) && value == 20 + round);
    }
    assert(ring_empty(&queue));

    /* 清空后复用：clear 对齐指针，旧值不再可见 */
    assert(ring_enqueue(&queue, 7));
    assert(ring_enqueue(&queue, 8));
    ring_clear(&queue);
    assert(ring_empty(&queue));
    assert(ring_length(&queue) == 0);
    assert(!ring_dequeue(&queue, &value));
    assert(ring_enqueue(&queue, 30));
    assert_ring_values(&queue, (const int[]){30}, 1);
}

static void test_flag_queue(void)
{
    FlagQueue queue;
    flag_init(&queue);
    int value = 97;

    /* 空队：tag 为 0，出队失败不写输出 */
    assert(flag_empty(&queue));
    assert(!flag_full(&queue));
    assert(!flag_dequeue(&queue, &value));
    assert(value == 97);

    /* 用满全部 FLAG_CAPACITY 个单元 */
    for (int i = 0; i < FLAG_CAPACITY; ++i)
    {
        assert(flag_enqueue(&queue, i + 1));
    }
    assert(flag_full(&queue));
    assert(!flag_empty(&queue));
    assert(!flag_enqueue(&queue, 99));

    /* 排空后回到「下标相等但为空」的状态，tag 区分了满与空 */
    for (int i = 0; i < FLAG_CAPACITY; ++i)
    {
        assert(flag_front(&queue, &value) && value == i + 1);
        assert(flag_dequeue(&queue, &value) && value == i + 1);
    }
    assert(flag_empty(&queue));
    assert(!flag_full(&queue));

    /* 排空后复用 */
    assert(flag_enqueue(&queue, 42));
    assert(flag_dequeue(&queue, &value) && value == 42);
    assert(flag_enqueue(&queue, 1));
    flag_clear(&queue);
    assert(flag_empty(&queue));
    assert(!flag_dequeue(&queue, &value));
}

static void test_len_queue(void)
{
    LenQueue queue;
    len_init(&queue);
    int value = 97;

    assert(len_empty(&queue));
    assert(len_length(&queue) == 0);
    assert(!len_dequeue(&queue, &value));
    assert(value == 97);
    assert(!len_front(&queue, &value));
    assert(value == 97);

    /* 长度法用满全部容量 */
    for (int i = 0; i < LEN_CAPACITY; ++i)
    {
        assert(len_enqueue(&queue, i + 1));
        assert(len_length(&queue) == i + 1);
    }
    assert(len_full(&queue));
    assert(!len_enqueue(&queue, 99));
    assert(len_length(&queue) == LEN_CAPACITY);

    /* 部分出队后 front 绕回，写入位置由 front + length 推出 */
    for (int i = 0; i < LEN_CAPACITY - 2; ++i)
    {
        assert(len_dequeue(&queue, &value) && value == i + 1);
    }
    for (int i = 0; i < LEN_CAPACITY - 2; ++i)
    {
        assert(len_enqueue(&queue, 50 + i));
    }
    assert(len_full(&queue));
    assert(len_front(&queue, &value) && value == LEN_CAPACITY - 1);
    assert(len_dequeue(&queue, &value) && value == LEN_CAPACITY - 1);
    assert(len_dequeue(&queue, &value) && value == LEN_CAPACITY);
    for (int i = 0; i < LEN_CAPACITY - 2; ++i)
    {
        assert(len_dequeue(&queue, &value) && value == 50 + i);
    }
    assert(len_empty(&queue));

    /* 清空后复用 */
    assert(len_enqueue(&queue, 7));
    len_clear(&queue);
    assert(len_empty(&queue));
    assert(len_enqueue(&queue, 8));
    assert(len_dequeue(&queue, &value) && value == 8);
}

static void test_link_queue(void)
{
    LinkQueue queue;
    assert(link_queue_init(&queue));
    int value = 97;

    /* 空队边界 */
    assert(link_queue_empty(&queue));
    assert(!link_queue_dequeue(&queue, &value));
    assert(value == 97);
    assert(!link_queue_front(&queue, &value));
    assert(value == 97);

    /* 先进先出 */
    assert(link_queue_enqueue(&queue, 4));
    assert(link_queue_enqueue(&queue, 7));
    assert(link_queue_enqueue(&queue, 9));
    assert(link_queue_front(&queue, &value) && value == 4);
    assert(link_queue_dequeue(&queue, &value) && value == 4);
    assert(link_queue_front(&queue, &value) && value == 7);

    /* 删至空：rear 复位后队列可继续复用 */
    assert(link_queue_dequeue(&queue, &value) && value == 7);
    assert(link_queue_dequeue(&queue, &value) && value == 9);
    assert(link_queue_empty(&queue));
    assert(!link_queue_dequeue(&queue, &value));
    assert(link_queue_enqueue(&queue, 11));
    assert(link_queue_front(&queue, &value) && value == 11);
    assert(link_queue_dequeue(&queue, &value) && value == 11);
    assert(link_queue_empty(&queue));

    /* 清空：释放全部数据结点，保留头结点，队列可复用 */
    assert(link_queue_enqueue(&queue, 1));
    assert(link_queue_enqueue(&queue, 2));
    link_queue_clear(&queue);
    assert(link_queue_empty(&queue));
    assert(!link_queue_dequeue(&queue, &value));
    assert(link_queue_enqueue(&queue, 3));
    assert(link_queue_dequeue(&queue, &value) && value == 3);
    assert(link_queue_empty(&queue));

    /* 清空后销毁 */
    assert(link_queue_enqueue(&queue, 5));
    link_queue_destroy(&queue);
}

static void test_queues(void)
{
    test_ring_queue();
    test_flag_queue();
    test_len_queue();
    test_link_queue();
}

#include <assert.h>
#include <string.h>

static void test_applications(void)
{
    char result[sizeof(unsigned int) * CHAR_BIT + 1];
    assert(format_unsigned(83, 8, result, 4) && strcmp(result, "123") == 0);
    assert(format_unsigned(0, 2, result, 2) && strcmp(result, "0") == 0);
    assert(format_unsigned(175, 16, result, 3) && strcmp(result, "AF") == 0);
    assert(!format_unsigned(83, 8, result, 3));
    assert(!format_unsigned(1, 1, result, sizeof(result)));
    assert(!format_unsigned(1, 17, result, sizeof(result)));
    assert(strcmp(result, "AF") == 0);
    assert(format_unsigned(UINT_MAX, 2, result, sizeof(result)));
    unsigned int remaining = UINT_MAX;
    const char *digit = result;
    while (remaining != 0)
    {
        assert(*digit++ == '1');
        remaining /= 2;
    }
    assert(*digit == '\0');

    unsigned long long value = 42;
    assert(factorial(0, &value) && value == 1);
    assert(factorial(4, &value) && value == 24);
    assert(fibonacci(0, &value) && value == 0);
    assert(fibonacci(1, &value) && value == 1);
    assert(fibonacci(5, &value) && value == 5);
    unsigned long long prev = 0;
    unsigned long long curr = 1;
    unsigned int index = 1;
    while (ULLONG_MAX - curr >= prev)
    {
        unsigned long long sum = curr + prev;
        prev = curr;
        curr = sum;
        ++index;
    }
    assert(fibonacci(index, &value) && value == curr);
    assert(!fibonacci(index + 1, &value) && value == curr);
    unsigned long long product = 1;
    unsigned int factor = 1;
    while (product <= ULLONG_MAX / (factor + 1))
    {
        product *= ++factor;
    }
    assert(factorial(factor, &value) && value == product);
    assert(!factorial(factor + 1, &value) && value == product);
}

static void test_expression_templates(void)
{
    assert(bracket_match(""));
    assert(bracket_match("([])"));
    assert(bracket_match("{[()]}"));
    assert(bracket_match("a(b)c[d]"));
    assert(!bracket_match("([)]"));
    assert(!bracket_match("(()"));
    assert(!bracket_match(")("));

    char postfix[64];
    strcpy(postfix, "unchanged");
    assert(infix_to_postfix("8 - 3 * ( 4 - 2 )", postfix, sizeof(postfix)));
    assert(strcmp(postfix, "8 3 4 2 - * -") == 0);
    assert(infix_to_postfix("8 + ( 1 + 2 * ( 3 - 4 ) + 5 ) - 6", postfix, sizeof(postfix)));
    assert(strcmp(postfix, "8 1 2 3 4 - * + 5 + + 6 -") == 0);
    assert(infix_to_postfix("1 + 2 * 3", postfix, sizeof(postfix)));
    assert(strcmp(postfix, "1 2 3 * +") == 0);
    assert(infix_to_postfix("total + ( tax * rate )", postfix, sizeof(postfix)));
    assert(strcmp(postfix, "total tax rate * +") == 0);
    strcpy(postfix, "unchanged");
    assert(!infix_to_postfix("1 + 2", postfix, 4));
    assert(strcmp(postfix, "unchanged") == 0);

    int value = 99;
    assert(postfix_eval("8 3 4 2 - * -", &value) && value == 2);
    assert(postfix_eval("12 3 2 - /", &value) && value == 12);
    assert(postfix_eval("1 2 3 * +", &value) && value == 7);
    value = 99;
    assert(!postfix_eval("1 0 /", &value) && value == 99);
    assert(!postfix_eval("1 2", &value) && value == 99);
    assert(!postfix_eval("", &value) && value == 99);
    assert(!postfix_eval("1 +", &value) && value == 99);

    assert(infix_eval("8 - 3 * ( 4 - 2 )", &value) && value == 2);
    assert(infix_eval("8 + ( 1 + 2 * ( 3 - 4 ) + 5 ) - 6", &value) && value == 6);
    assert(infix_eval("8 - 3 - 2", &value) && value == 3);
    assert(infix_eval("1 + 2 * 3", &value) && value == 7);
    assert(infix_eval("7 / 2", &value) && value == 3);
    value = 99;
    assert(!infix_eval("1 / 0", &value) && value == 99);

    const char *const invalid[] = {
        "", "   ", "1 +", "1 2", "1 2 +", "1 + ( ) 2", "1 ( 2 )", "( 1 ) 2",
        "( )", "1 + * 2", "1 + 2 )", "( 1 + 2",
    };
    for (size_t i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i)
    {
        assert(!infix_to_postfix(invalid[i], postfix, sizeof(postfix)));
        assert(strcmp(postfix, "unchanged") == 0);
        assert(!infix_eval(invalid[i], &value) && value == 99);
    }

    char many_tokens[2 * INFIX_TOKENS + 2] = "1";
    size_t end = 1;
    for (int i = 1; i < INFIX_TOKENS / 2; ++i)
    {
        memcpy(many_tokens + end, " + 1", sizeof(" + 1"));
        end += sizeof(" + 1") - 1;
    }
    char long_postfix[POSTFIX_CAPACITY];
    assert(infix_to_postfix(many_tokens, long_postfix, sizeof(long_postfix)));
    assert(postfix_eval(long_postfix, &value) && value == INFIX_TOKENS / 2);
    memcpy(many_tokens + end, " + 1", sizeof(" + 1"));
    strcpy(long_postfix, "unchanged");
    assert(!infix_to_postfix(many_tokens, long_postfix, sizeof(long_postfix)));
    assert(strcmp(long_postfix, "unchanged") == 0);
}

static void test_queue_and_stack_simulation(void)
{
    QueueByStacks queue;
    qbs_init(&queue);
    int value = 0;
    assert(qbs_empty(&queue) && qbs_length(&queue) == 0);
    assert(!qbs_dequeue(&queue, &value) && value == 0);
    assert(!qbs_front(&queue, &value) && value == 0);
    assert(qbs_enqueue(&queue, 1));
    assert(qbs_enqueue(&queue, 2));
    assert(qbs_enqueue(&queue, 3));
    assert(qbs_length(&queue) == 3 && !qbs_empty(&queue));
    assert(qbs_front(&queue, &value) && value == 1);
    assert(qbs_dequeue(&queue, &value) && value == 1);
    assert(qbs_enqueue(&queue, 4));
    assert(qbs_length(&queue) == 3);
    assert(qbs_dequeue(&queue, &value) && value == 2);
    assert(qbs_dequeue(&queue, &value) && value == 3);
    assert(qbs_dequeue(&queue, &value) && value == 4);
    assert(qbs_empty(&queue));
    assert(!qbs_dequeue(&queue, &value));

    for (int i = 0; i < SEQ_CAPACITY; ++i)
    {
        assert(qbs_enqueue(&queue, i));
    }
    assert(!qbs_enqueue(&queue, SEQ_CAPACITY));
    assert(qbs_front(&queue, &value) && value == 0);
    assert(qbs_length(&queue) == SEQ_CAPACITY);
    for (int i = SEQ_CAPACITY; i < 2 * SEQ_CAPACITY; ++i)
    {
        assert(qbs_enqueue(&queue, i));
    }
    assert(qbs_length(&queue) == 2 * SEQ_CAPACITY);
    assert(qbs_dequeue(&queue, &value) && value == 0);
    assert(!qbs_enqueue(&queue, 2 * SEQ_CAPACITY));
    for (int i = 1; i < 2 * SEQ_CAPACITY; ++i)
    {
        assert(qbs_dequeue(&queue, &value) && value == i);
    }
    assert(qbs_empty(&queue));

    StackByQueues stack;
    sbq_init(&stack);
    assert(sbq_empty(&stack) && sbq_length(&stack) == 0);
    assert(!sbq_pop(&stack, &value));
    assert(!sbq_peek(&stack, &value));
    assert(sbq_push(&stack, 1));
    assert(sbq_push(&stack, 2));
    assert(sbq_push(&stack, 3));
    assert(sbq_length(&stack) == 3);
    assert(sbq_peek(&stack, &value) && value == 3);
    assert(sbq_pop(&stack, &value) && value == 3);
    assert(sbq_peek(&stack, &value) && value == 2);
    assert(sbq_pop(&stack, &value) && value == 2);
    assert(sbq_pop(&stack, &value) && value == 1);
    assert(sbq_empty(&stack));
    assert(!sbq_pop(&stack, &value));
    for (int i = 0; i < LEN_CAPACITY; ++i)
    {
        assert(sbq_push(&stack, i));
    }
    assert(!sbq_push(&stack, 99));
    assert(sbq_length(&stack) == LEN_CAPACITY);
}

static void test_deque_and_hanoi(void)
{
    Deque deque;
    deque_init(&deque);
    int value = 0;
    assert(deque_empty(&deque) && deque_length(&deque) == 0);
    assert(!deque_pop_front(&deque, &value));
    assert(!deque_pop_back(&deque, &value));
    assert(!deque_front(&deque, &value));
    assert(!deque_back(&deque, &value));
    assert(deque_push_back(&deque, 1));
    assert(deque_push_back(&deque, 2));
    assert(deque_push_front(&deque, 0));
    assert(deque_length(&deque) == 3);
    assert(deque_front(&deque, &value) && value == 0);
    assert(deque_back(&deque, &value) && value == 2);
    assert(deque_pop_front(&deque, &value) && value == 0);
    assert(deque_pop_back(&deque, &value) && value == 2);
    assert(deque_length(&deque) == 1);
    assert(deque_pop_front(&deque, &value) && value == 1);
    assert(deque_empty(&deque));

    for (int i = 0; i < DEQUE_CAPACITY; ++i)
    {
        assert(deque_push_back(&deque, i));
    }
    assert(deque_full(&deque));
    assert(!deque_push_back(&deque, 99));
    assert(!deque_push_front(&deque, 99));
    assert(deque_pop_front(&deque, &value) && value == 0);
    assert(deque_pop_front(&deque, &value) && value == 1);
    assert(deque_push_front(&deque, -1));
    assert(deque_push_front(&deque, -2));
    assert(deque_front(&deque, &value) && value == -2);
    assert(deque_back(&deque, &value) && value == DEQUE_CAPACITY - 1);
    assert(deque_length(&deque) == DEQUE_CAPACITY);

    HanoiMove moves[8];
    size_t count = 5;
    assert(!hanoi(3, 'A', 'C', 'B', moves, 6, &count) && count == 5);
    assert(hanoi(3, 'A', 'C', 'B', moves, 7, &count) && count == 7);
    assert(moves[0].disk == 1 && moves[0].from == 'A' && moves[0].to == 'C');
    assert(moves[3].disk == 3 && moves[3].from == 'A' && moves[3].to == 'C');
    assert(moves[6].disk == 1 && moves[6].from == 'A' && moves[6].to == 'C');
    assert(hanoi(0, 'A', 'C', 'B', moves, 0, &count) && count == 0);
}

static void test_exercises(void)
{
    const int in[] = {1, 2, 3};
    assert(stack_permutation(in, (const int[]){2, 1, 3}, 3));
    assert(stack_permutation(in, (const int[]){1, 2, 3}, 3));
    assert(stack_permutation(in, (const int[]){3, 2, 1}, 3));
    assert(stack_permutation(in, (const int[]){1, 3, 2}, 3));
    assert(!stack_permutation(in, (const int[]){3, 1, 2}, 3));
    assert(stack_permutation(in, in, 0));

    assert(can_enqueue_ring(0, 3, 5));
    assert(!can_enqueue_ring(0, 4, 5));
    assert(can_enqueue_length(4, 5));
    assert(!can_enqueue_length(5, 5));

    assert(longest_valid_brackets("") == 0);
    assert(longest_valid_brackets("(()") == 2);
    assert(longest_valid_brackets(")()())") == 4);
    assert(longest_valid_brackets("()(()") == 2);
    assert(longest_valid_brackets("()(())") == 6);

    MinStack stack;
    minstack_init(&stack);
    int value = 0;
    assert(minstack_empty(&stack));
    assert(!minstack_min(&stack, &value));
    assert(!minstack_top(&stack, &value));
    assert(!minstack_pop(&stack, &value));
    assert(minstack_push(&stack, 3));
    assert(minstack_push(&stack, 1));
    assert(minstack_push(&stack, 2));
    assert(minstack_min(&stack, &value) && value == 1);
    assert(minstack_top(&stack, &value) && value == 2);
    assert(minstack_pop(&stack, &value) && value == 2);
    assert(minstack_min(&stack, &value) && value == 1);
    assert(minstack_pop(&stack, &value) && value == 1);
    assert(minstack_min(&stack, &value) && value == 3);
    assert(minstack_pop(&stack, &value) && value == 3);
    assert(minstack_empty(&stack));
    assert(!minstack_min(&stack, &value));
    assert(minstack_push(&stack, 2));
    assert(minstack_push(&stack, 2));
    assert(minstack_pop(&stack, &value) && value == 2);
    assert(minstack_min(&stack, &value) && value == 2);

    const int values[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int out[8];
    assert(sliding_window_max(values, 8, 3, out) == 6);
    const int expected[] = {3, 3, 5, 5, 6, 7};
    for (int i = 0; i < 6; ++i)
    {
        assert(out[i] == expected[i]);
    }
    assert(sliding_window_max(values, 8, 1, out) == 8);
    for (int i = 0; i < 8; ++i)
    {
        assert(out[i] == values[i]);
    }
    assert(sliding_window_max(values, 8, 0, out) == -1);
    assert(sliding_window_max(values, 8, 9, out) == -1);
    assert(sliding_window_max(values, 8, DEQUE_CAPACITY + 1, out) == -1);

    int descending[2 * DEQUE_CAPACITY];
    int maxima[DEQUE_CAPACITY + 1];
    for (int i = 0; i < 2 * DEQUE_CAPACITY; ++i)
    {
        descending[i] = 2 * DEQUE_CAPACITY - i;
    }
    assert(sliding_window_max(descending, 2 * DEQUE_CAPACITY, DEQUE_CAPACITY, maxima) ==
           DEQUE_CAPACITY + 1);
    for (int i = 0; i <= DEQUE_CAPACITY; ++i)
    {
        assert(maxima[i] == descending[i]);
    }
}

int main(void)
{
    test_stacks();
    test_queues();
    test_applications();
    test_expression_templates();
    test_queue_and_stack_simulation();
    test_deque_and_hanoi();
    test_exercises();
    return 0;
}
