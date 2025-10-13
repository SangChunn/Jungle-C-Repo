#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "Q5_E_BT.c"  

// ===== 테스트 유틸 =====
static int countNodes(BTNode *root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

static void inorderFill(BTNode *root, int *arr, int *idx) {
    if (!root) return;
    inorderFill(root->left, arr, idx);
    arr[(*idx)++] = root->item;
    inorderFill(root->right, arr, idx);
}

static void inorderExpectEq(BTNode *root, const int *expect, int n) {
    int nodes = countNodes(root);
    assert(nodes == n);
    int *got = malloc(sizeof(int) * nodes);
    assert(got != NULL);
    int idx = 0;
    inorderFill(root, got, &idx);
    assert(idx == n);
    for (int i = 0; i < n; i++) {
        assert(got[i] == expect[i]);
    }
    free(got);
}

// ===== 테스트 트리 빌더 =====
static BTNode* build_prompt_example(void) {
    //        4
    //      /   \
    //     5     2
    //      \   / \
    //       6 3   1
    BTNode *n4 = createBTNode(4);
    BTNode *n5 = createBTNode(5);
    BTNode *n2 = createBTNode(2);
    BTNode *n6 = createBTNode(6);
    BTNode *n3 = createBTNode(3);
    BTNode *n1 = createBTNode(1);

    n4->left  = n5;
    n4->right = n2;
    n5->right = n6;
    n2->left  = n3;
    n2->right = n1;
    return n4;
}

static BTNode* build_single(void) {
    return createBTNode(42);
}

static BTNode* build_left_skew(void) {
    BTNode *n3 = createBTNode(3);
    BTNode *n2 = createBTNode(2);
    BTNode *n1 = createBTNode(1);
    n3->left = n2;
    n2->left = n1;
    return n3;
}

static BTNode* build_with_dups(void) {
    BTNode *n2a = createBTNode(2);
    BTNode *n2b = createBTNode(2);
    BTNode *n2c = createBTNode(2);
    n2a->left = n2b;
    n2a->right = n2c;
    return n2a;
}

// ===== 테스트 케이스 =====
static void test_null(void) {
    BTNode *root = NULL;
    mirrorTree(root);
    assert(root == NULL);
}

static void test_single(void) {
    BTNode *root = build_single();
    const int before[] = {42};
    inorderExpectEq(root, before, 1);
    mirrorTree(root);
    const int after[] = {42};
    inorderExpectEq(root, after, 1);
    removeAll(&root);
}

static void test_prompt_example(void) {
    // 예시의 중위순회:
    // 원래: 5 6 4 3 2 1
    // 미러: 1 2 3 4 6 5
    BTNode *root = build_prompt_example();
    const int before[] = {5, 6, 4, 3, 2, 1};
    inorderExpectEq(root, before, 6);

    mirrorTree(root);
    const int after[]  = {1, 2, 3, 4, 6, 5};
    inorderExpectEq(root, after, 6);

    // 두 번 미러 → 원상복귀
    mirrorTree(root);
    inorderExpectEq(root, before, 6);

    removeAll(&root);
}

static void test_left_skew(void) {
    // 왼쪽 편향(3-2-1)의 중위는 [1,2,3]
    // 미러 후 오른쪽 편향이 되고 중위는 [3,2,1]
    BTNode *root = build_left_skew();
    const int before[] = {1, 2, 3};
    inorderExpectEq(root, before, 3);

    mirrorTree(root);
    const int after[] = {3, 2, 1};
    inorderExpectEq(root, after, 3);

    mirrorTree(root);
    inorderExpectEq(root, before, 3);

    removeAll(&root);
}

static void test_duplicates(void) {
    // 중위(좌,루트,우): [2,2,2] 유지
    BTNode *root = build_with_dups();
    const int before[] = {2, 2, 2};
    inorderExpectEq(root, before, 3);
    mirrorTree(root);
    const int after[] = {2, 2, 2};
    inorderExpectEq(root, after, 3);
    removeAll(&root);
}

// ===== main =====
int main(void) {
    test_null();
    test_single();
    test_prompt_example();
    test_left_skew();
    test_duplicates();

    printf("✅ ALL MIRROR TREE TESTS PASSED\n");
    return 0;
}