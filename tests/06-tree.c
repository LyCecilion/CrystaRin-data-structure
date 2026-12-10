/* 测试驱动：拼接在 notes/06-tree/tree.md 的全部 C 代码块之后。
   示例树 T8：A 左 B 右 E；B 仅右 C；C 仅左 D；E 仅右 F；F 仅左 G；G 左 H 右 K。*/

#include <assert.h>

/* 遍历输出捕获：用 freopen 太重，直接重新定义 printf  Macro 拦截太脏——
   改为逐函数用临时缓冲区验证不可行（printf 无法重定向到内存），
   故遍历类只验证结构与其他返回值类函数。*/

static int count_nodes(const BiNode *root)
{
    if (root == NULL)
    {
        return 0;
    }
    return 1 + count_nodes(root->lchild) + count_nodes(root->rchild);
}

int main(void)
{
    assert(bitree_create_level("@#") == NULL);
    assert(bitree_create_preorder("@") == NULL);
    assert(bitree_rebuild("", "", 0) == NULL);
    assert(bitree_leaf_count(NULL) == 0);

    /* 层序建立：ABE@@CF# => A 左 B 右 E；B 无孩子；E 左 C 右 F */
    BiNode *small = bitree_create_level("ABE@@CF#");
    assert(small != NULL && small->data == 'A');
    assert(small->lchild != NULL && small->lchild->data == 'B');
    assert(small->rchild != NULL && small->rchild->data == 'E');
    assert(small->lchild->lchild == NULL && small->lchild->rchild == NULL);
    assert(small->rchild->lchild != NULL && small->rchild->lchild->data == 'C');
    assert(small->rchild->rchild != NULL && small->rchild->rchild->data == 'F');
    assert(bitree_count(small) == 5);
    assert(bitree_leaf_count(small) == 3);
    assert(bitree_depth(small) == 3);
    assert(bitree_find(small, 'C') == small->rchild->lchild);
    assert(bitree_find(small, 'Z') == NULL);
    bitree_destroy(small);

    /* 第 1024 个位置仍可放真结点；多一个占位也算超限。 */
    char level_input[CREATE_QUEUE_CAPACITY + 3];
    memset(level_input, 'A', CREATE_QUEUE_CAPACITY - 1);
    level_input[CREATE_QUEUE_CAPACITY - 1] = 'Z';
    level_input[CREATE_QUEUE_CAPACITY] = '#';
    level_input[CREATE_QUEUE_CAPACITY + 1] = '\0';
    BiNode *full = bitree_create_level(level_input);
    assert(bitree_count(full) == CREATE_QUEUE_CAPACITY);
    const BiNode *last = full;
    while (last->lchild != NULL)
    {
        last = last->lchild;
    }
    assert(last->data == 'Z' && last->rchild == NULL);
    levelorder(full);
    printf("\n");
    bitree_destroy(full);
    level_input[CREATE_QUEUE_CAPACITY] = '@';
    level_input[CREATE_QUEUE_CAPACITY + 1] = '#';
    level_input[CREATE_QUEUE_CAPACITY + 2] = '\0';
    assert(bitree_create_level(level_input) == NULL);

    /* 左链恰好填满中序栈，再访问根的右孩子：结点总数可超过栈容量。 */
    BiNode left_chain[TRAVERSE_STACK_CAPACITY];
    BiNode right_leaf = {.data = 'R'};
    left_chain[0] = (BiNode){.data = 'L', .rchild = &right_leaf};
    for (int i = 1; i < TRAVERSE_STACK_CAPACITY; ++i)
    {
        left_chain[i] = (BiNode){.data = 'L'};
        left_chain[i - 1].lchild = &left_chain[i];
    }
    inorder_iterative(left_chain);
    printf("\n");

    /* 递归建立：带空位标记先序 "ABE@@CF#"? 不适用——换 T8 的先序串。
       T8 先序带空位：A B @ C D @ @ @ @ E @ F G H @ @ K @ @ @
       逐个推：A( B(@, C(D(@,@),@)), E(@, F(G(H(@,@),K(@,@)),@))) */
    BiNode *t8 = bitree_create_preorder("AB@CD@@@E@FGH@@K@@@");
    assert(t8 != NULL && t8->data == 'A');
    /* 结构核对 */
    assert(t8->lchild->data == 'B');
    assert(t8->lchild->lchild == NULL);
    assert(t8->lchild->rchild->data == 'C');
    assert(t8->lchild->rchild->lchild->data == 'D');
    assert(t8->lchild->rchild->rchild == NULL);
    assert(t8->rchild->data == 'E');
    assert(t8->rchild->lchild == NULL);
    assert(t8->rchild->rchild->data == 'F');
    assert(t8->rchild->rchild->lchild->data == 'G');
    assert(t8->rchild->rchild->rchild == NULL);
    BiNode *g = t8->rchild->rchild->lchild;
    assert(g->lchild->data == 'H' && g->rchild->data == 'K');
    assert(bitree_count(t8) == 9);
    assert(bitree_leaf_count(t8) == 3); /* D、H、K */
    assert(bitree_depth(t8) == 5);
    /* 由遍历序列重建 T8 */
    BiNode *rebuilt = bitree_rebuild("ABCDEFGHK", "BDCAEHGKF", 9);
    assert(rebuilt != NULL);
    assert(count_nodes(rebuilt) == 9);
    assert(rebuilt->data == 'A');
    assert(rebuilt->lchild->data == 'B');
    assert(rebuilt->lchild->rchild->data == 'C');
    assert(rebuilt->rchild->rchild->lchild->lchild->data == 'H');
    assert(rebuilt->rchild->rchild->lchild->rchild->data == 'K');
    bitree_destroy(rebuilt);

    /* 遍历函数至少要不崩溃（输出到 stdout，内容已由人工核对写进正文） */
    preorder(t8);
    printf("\n");
    inorder(t8);
    printf("\n");
    postorder(t8);
    printf("\n");
    levelorder(t8);
    printf("\n");
    inorder_iterative(t8);
    printf("\n");
    bitree_destroy(t8);

    /* 中序线索二叉树：手工构建与 T8 同构的线索树 */
    ThreadNode nodes[9];
    const char *names = "ABCDEFGHK";
    for (int i = 0; i < 9; ++i)
    {
        nodes[i].data = names[i];
        nodes[i].lchild = NULL;
        nodes[i].rchild = NULL;
        nodes[i].ltag = false;
        nodes[i].rtag = false;
    }
    ThreadNode *na = &nodes[0], *nb = &nodes[1], *nc = &nodes[2], *nd = &nodes[3];
    ThreadNode *ne = &nodes[4], *nf = &nodes[5], *ng = &nodes[6], *nh = &nodes[7];
    ThreadNode *nk = &nodes[8];
    na->lchild = nb; na->rchild = ne;
    nb->rchild = nc;
    nc->lchild = nd;
    ne->rchild = nf;
    nf->lchild = ng;
    ng->lchild = nh; ng->rchild = nk;
    thread_tree_inthread(na);
    /* 线索核对：D 无左孩子 → 前驱是 B；D 无右孩子 → 后继是 C */
    assert(nd->ltag && nd->lchild == nb);
    assert(nd->rtag && nd->rchild == nc);
    /* 中序 B,D,C,A,E,H,G,K,F：H 的前驱是 E、后继是 G；K 的前驱是 G、后继是 F */
    assert(nh->ltag && nh->lchild == ne);
    assert(nh->rtag && nh->rchild == ng);
    assert(nk->ltag && nk->lchild == ng);
    assert(nk->rtag && nk->rchild == nf);
    /* F 无右孩子 → 后继不存在（序列末）→ NULL */
    assert(nf->rtag && nf->rchild == NULL);
    /* B 无左孩子 → 前驱不存在 → NULL */
    assert(nb->ltag && nb->lchild == NULL);
    /* 遍历：thread_inorder 应输出 BDCAEHGKF（由人工核对，这里验证 next/prev） */
    assert(thread_inorder_next(nd) == nc);
    assert(thread_inorder_next(nc) == na);
    assert(thread_inorder_next(na) == ne);
    assert(thread_inorder_next(ne) == nh);
    assert(thread_inorder_next(nh) == ng);
    assert(thread_inorder_next(ng) == nk);
    assert(thread_inorder_next(nk) == nf);
    assert(thread_inorder_next(nf) == NULL);
    assert(thread_inorder_prev(na) == nc);
    assert(thread_inorder_prev(nf) == nk);
    thread_inorder(na);
    printf("\n");

    /* Huffman：a:5 b:9 c:12 d:13 e:16 f:45 */
    HuffmanTree hf;
    const char *chars = "abcdef";
    const float weights[6] = {5, 9, 12, 13, 16, 45};
    huffman_build(&hf, chars, weights, 6);
    /* 根在下标 2n-2 = 10，权值 100 */
    assert(hf.nodes[10].parent == -1);
    assert(hf.nodes[10].weight == 100.0f);
    /* 总结点数 2n-1 = 11，无度为 1 的结点 */
    for (int i = 0; i < 11; ++i)
    {
        bool has_l = hf.nodes[i].lchild != -1;
        bool has_r = hf.nodes[i].rchild != -1;
        assert(has_l == has_r);
    }
    /* 编码：f 是最大权，码长应最短；验证每个叶子的码长与 WPL 吻合 */
    float wpl = 0;
    for (int i = 0; i < 6; ++i)
    {
        HuffmanCode code;
        huffman_encode(&hf, i, &code);
        assert(code.length >= 1 && code.length <= 5);
        wpl += weights[i] * (float)code.length;
    }
    assert(wpl == 224.0f);
    /* 端到端译码：把 "fead" 按编码表拼成位串再译回来。
       不假设具体码形（左右摆放不唯一），用编码表动态拼接 */
    char bits[256];
    int nbits = 0;
    const char *message = "fead";
    for (const char *mp = message; *mp != '\0'; ++mp)
    {
        int leaf = -1;
        for (int i = 0; i < 6; ++i)
        {
            if (chars[i] == *mp)
            {
                leaf = i;
            }
        }
        HuffmanCode code;
        huffman_encode(&hf, leaf, &code);
        for (int i = 0; i < code.length; ++i)
        {
            bits[nbits++] = code.bits[i];
        }
    }
    bits[nbits] = '\0';
    char decoded[16];
    int decoded_len = huffman_decode(&hf, bits, decoded, 16);
    assert(decoded_len == 4);
    assert(decoded[0] == 'f' && decoded[1] == 'e' && decoded[2] == 'a' && decoded[3] == 'd');
    /* c、d 共用双亲：翻转末位仍能译出完整电文，但最后一个字符变了。 */
    char last_bit = bits[nbits - 1];
    bits[nbits - 1] = (last_bit == '0') ? '1' : '0';
    assert(huffman_decode(&hf, bits, decoded, 16) == 4);
    assert(memcmp(decoded, "feac", 4) == 0);

    /* 截掉 d 的最后一位，结尾必定停在分支结点。 */
    bits[nbits - 1] = '\0';
    assert(huffman_decode(&hf, bits, decoded, 16) == -1);
    bits[nbits - 1] = 'x';
    assert(huffman_decode(&hf, bits, decoded, 16) == -1);
    bits[nbits - 1] = last_bit;
    assert(huffman_decode(&hf, bits, decoded, 3) == -1);

    printf("06-tree 全部断言通过\n");
    return 0;
}
