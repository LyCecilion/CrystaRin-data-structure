#include <assert.h>
#include <limits.h>

static void test_sequential_search(void)
{
    int keys[] = {21, 4, 15, 4, 9, 0};
    assert(sequential_find(keys, 5, 4) == 1);
    assert(sequential_find(keys, 5, 9) == 4);
    assert(sequential_find(keys, 5, 0) == -1);
    assert(sequential_find(NULL, 0, 0) == -1);
    assert(sentinel_find(keys, 5, 4) == 1);
    assert(sentinel_find(keys, 5, 9) == 4);
    assert(sentinel_find(keys, 5, 12) == -1);
    assert(keys[0] == 21 && keys[1] == 4 && keys[2] == 15 && keys[3] == 4 && keys[4] == 9);

    int empty[1];
    assert(sentinel_find(empty, 0, 0) == -1);
}

static void test_binary_search(void)
{
    const int keys[] = {4, 9, 15, 21, 28, 36};
    for (int i = 0; i < 6; ++i)
    {
        assert(binary_find(keys, 6, keys[i]) == i);
    }
    assert(binary_find(keys, 6, 3) == -1);
    assert(binary_find(keys, 6, 12) == -1);
    assert(binary_find(keys, 6, 37) == -1);
    assert(binary_find(keys, 1, 4) == 0);
    assert(binary_find(keys, 1, 3) == -1);
    assert(binary_find(NULL, 0, 4) == -1);
}

static void test_block_search(void)
{
    const int keys[] = {8, 4, 11, 23, 15, 19, 15, 37, 29};
    const BlockEntry blocks[] = {{11, 0}, {23, 3}, {37, 7}};
    assert(block_find(keys, 9, blocks, 3, 4) == 1);
    assert(block_find(keys, 9, blocks, 3, 11) == 2);
    assert(block_find(keys, 9, blocks, 3, 15) == 4);
    assert(block_find(keys, 9, blocks, 3, 29) == 8);
    assert(block_find(keys, 9, blocks, 3, 37) == 7);
    assert(block_find(keys, 9, blocks, 3, 13) == -1);
    assert(block_find(keys, 9, blocks, 3, 40) == -1);
    assert(block_find(NULL, 0, NULL, 0, 4) == -1);
}

static void expect_bst_keys(const SearchNode *root, const int *keys, int length, int *index)
{
    if (root != NULL)
    {
        expect_bst_keys(root->left, keys, length, index);
        assert(*index < length && root->key == keys[*index]);
        ++*index;
        expect_bst_keys(root->right, keys, length, index);
    }
}

static void assert_bst_keys(const SearchNode *root, const int *keys, int length)
{
    int index = 0;
    expect_bst_keys(root, keys, length, &index);
    assert(index == length);
    for (int i = 0; i < length; ++i)
    {
        const SearchNode *node = bst_find(root, keys[i]);
        assert(node != NULL && node->key == keys[i]);
    }
}

static void test_bst(void)
{
    SearchNode *root = NULL;
    assert(bst_min(root) == NULL && bst_max(root) == NULL);
    assert(bst_find(root, 30) == NULL && !bst_remove(&root, 30));

    const int input[] = {30, 20, 50, 10, 25, 40, 45, 60};
    for (int i = 0; i < 8; ++i)
    {
        assert(bst_insert(&root, input[i]));
    }
    assert(!bst_insert(&root, 30));
    assert(!bst_remove(&root, 35));
    assert(bst_min(root)->key == 10 && bst_max(root)->key == 60);
    assert_bst_keys(root, (int[]){10, 20, 25, 30, 40, 45, 50, 60}, 8);

    assert(bst_remove(&root, 30));
    assert(bst_find(root, 30) == NULL);
    assert_bst_keys(root, (int[]){10, 20, 25, 40, 45, 50, 60}, 7);

    assert(bst_remove(&root, 20));
    assert_bst_keys(root, (int[]){10, 25, 40, 45, 50, 60}, 6);
    assert(bst_remove(&root, 50));
    assert(bst_remove(&root, 45));
    assert(bst_remove(&root, 60));
    assert_bst_keys(root, (int[]){10, 25, 40}, 3);

    assert(bst_remove(&root, 40));
    assert_bst_keys(root, (int[]){10, 25}, 2);
    assert(bst_remove(&root, 25));
    assert(bst_remove(&root, 10));
    assert(root == NULL);

    assert(bst_insert(&root, INT_MIN));
    assert(bst_insert(&root, INT_MAX));
    assert(bst_remove(&root, INT_MIN));
    assert_bst_keys(root, (int[]){INT_MAX}, 1);
    bst_destroy(root);
}

static void test_hash_deleted_slot(void)
{
    HashSlot slots[7] = {0};
    assert(hash_insert(slots, 7, 5));
    assert(hash_insert(slots, 7, 12));
    assert(hash_insert(slots, 7, 19));
    assert(hash_find(slots, 7, 19) == 0);
    assert(hash_remove(slots, 7, 12));
    assert(!hash_remove(slots, 7, 12));
    assert(hash_find(slots, 7, 12) == -1);
    assert(hash_find(slots, 7, 19) == 0);
    assert(!hash_insert(slots, 7, 19));
    assert(hash_insert(slots, 7, 26));
    assert(hash_find(slots, 7, 26) == 6);
    assert(hash_insert(slots, 7, 0));
    assert(hash_insert(slots, 7, -1));
    assert(hash_find(slots, 7, 0) == 1);
    assert(hash_find(slots, 7, -1) == 2);
}

static void test_hash_without_empty_slot(void)
{
    HashSlot slots[3] = {0};
    assert(hash_insert(slots, 3, 0));
    assert(hash_insert(slots, 3, 3));
    assert(hash_insert(slots, 3, 6));
    assert(!hash_insert(slots, 3, 9));
    assert(hash_find(slots, 3, 9) == -1);

    assert(hash_remove(slots, 3, 3));
    assert(!hash_insert(slots, 3, 6));
    assert(hash_find(slots, 3, 9) == -1);
    assert(hash_insert(slots, 3, 9));
    assert(hash_find(slots, 3, 9) == 1);
    assert(hash_find(slots, 3, 6) == 2);

    HashSlot single[1] = {0};
    assert(hash_insert(single, 1, INT_MIN));
    assert(hash_remove(single, 1, INT_MIN));
    assert(hash_find(single, 1, INT_MIN) == -1);
    assert(hash_insert(single, 1, INT_MAX));
    assert(hash_find(single, 1, INT_MAX) == 0);
}

int main(void)
{
    test_sequential_search();
    test_binary_search();
    test_block_search();
    test_bst();
    test_hash_deleted_slot();
    test_hash_without_empty_slot();
    return 0;
}
