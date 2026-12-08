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
    /* 损坏电文：最后截掉一位 */
    bits[nbits - 1] = '\0';
    /* 截掉的是 'd' 编码的最后一位，译码应失败或长度变短——
       取决于截断后是否恰好仍构成完整前缀。改为追加一个非法后缀更确定：
       但所有位都是 0/1 必然合法……验证「不完整电文」：用单个 '0' 截自长码 */
    HuffmanCode ca;
    huffman_encode(&hf, 0, &ca); /* a 的编码长 4 */
    char incomplete[8];
    incomplete[0] = ca.bits[0];
    incomplete[1] = '\0'; /* 只有第一位，必然走不到叶子（根到任何叶子 >=1 步，但 a 需要 4 步） */
    /* 若第一位恰好构成某个单字符编码则不能保证失败——f 的编码是 '1'，
       而 a 的编码以 '0' 开头，单个 '0' 必停在半路 */
    if (ca.bits[0] == '0')
    {
        assert(huffman_decode(&hf, incomplete, decoded, 16) == -1);
    }

    printf("06-tree 全部断言通过\n");
    return 0;
}
