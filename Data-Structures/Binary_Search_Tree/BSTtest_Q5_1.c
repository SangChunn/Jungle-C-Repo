#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "Q5_F_BST.c"

/************** 유틸: inorder 수집/검증, BST 유효성 체크 **************/
static int countNodes(BSTNode *r) {
    if (!r) return 0;
    return 1 + countNodes(r->left) + countNodes(r->right);
}

static void inorderFill(BSTNode *r, int *a, int *idx) {
    if (!r) return;
    inorderFill(r->left, a, idx);
    a[(*idx)++] = r->item;
    inorderFill(r->right, a, idx);
}

static void expect_inorder_eq(const char *tag, BSTNode *r, const int *expect, int n) {
    int cnt = countNodes(r);
    assert(cnt == n);
    int *got = (int*)malloc(sizeof(int)*cnt);
    assert(got);
    int idx = 0;
    inorderFill(r, got, &idx);
    assert(idx == n);

    int ok = 1;
    for (int i = 0; i < n; i++) {
        if (got[i] != expect[i]) { ok = 0; break; }
    }

    if (!ok) {
        printf("❌ %s\n  got:    ", tag);
        for (int i = 0; i < n; i++) printf("%d ", got[i]); puts("");
        printf("  expect: ");
        for (int i = 0; i < n; i++) printf("%d ", expect[i]); puts("");
    } else {
        printf("✅ %s\n", tag);
    }
    free(got);
    assert(ok);
}

// BST 속성 검사: 모든 노드가 (min < node < max) 를 만족
static int isBSTRange(BSTNode *r, long long minv, long long maxv) {
    if (!r) return 1;
    if (!(minv < r->item && r->item < maxv)) return 0;
    return isBSTRange(r->left, minv, r->item) &&
           isBSTRange(r->right, r->item, maxv);
}

static void expect_is_bst(const char *tag, BSTNode *r) {
    int ok = isBSTRange(r, -9223372036854775807LL-1, 9223372036854775807LL);
    if (!ok) printf("❌ %s: BST property violated\n", tag);
    else     printf("✅ %s: BST property OK\n", tag);
    assert(ok);
}

/************** 케이스 빌더 **************/
static BSTNode* build_sample(void) {
    // 예시 트리: 20, 15, 50, 10, 18, 25, 80
    BSTNode *root = NULL;
    int vals[] = {20, 15, 50, 10, 18, 25, 80};
    for (int i = 0; i < (int)(sizeof(vals)/sizeof(vals[0])); i++)
        insertBSTNode(&root, vals[i]);
    return root;
}

/************** 테스트 **************/
static void TC_delete_leaf(void) {
    BSTNode *root = build_sample();             // inorder: 10 15 18 20 25 50 80
    root = removeNodeFromTree(root, 18);        // 18(leaf) 삭제
    int expect[] = {10, 15, 20, 25, 50, 80};
    expect_inorder_eq("leaf delete (18)", root, expect, 6);
    expect_is_bst("leaf delete (BST OK)", root);
    removeAll(&root);
}

static void TC_delete_one_child(void) {
    // 25의 오른쪽에 26을 추가해서, 25가 "자식 1개"가 되도록
    BSTNode *root = build_sample();
    insertBSTNode(&root, 26);
    // inorder: 10 15 18 20 25 26 50 80
    root = removeNodeFromTree(root, 25);        // 25 삭제 → 26으로 치환
    int expect[] = {10, 15, 18, 20, 26, 50, 80};
    expect_inorder_eq("one-child delete (25)", root, expect, 7);
    expect_is_bst("one-child delete (BST OK)", root);
    removeAll(&root);
}

static void TC_delete_two_children_middle(void) {
    // 15는 두 자식(10,18) 보유
    BSTNode *root = build_sample();
    root = removeNodeFromTree(root, 15);
    // 구현이 "오른쪽 서브트리의 최소값(=18)로 대체"라면 inorder는:
    int expect[] = {10, 18, 20, 25, 50, 80};
    expect_inorder_eq("two-children delete (15)", root, expect, 6);
    expect_is_bst("two-children delete (BST OK)", root);
    removeAll(&root);
}

static void TC_delete_root_two_children(void) {
    // root=20 (두 자식 모두)
    BSTNode *root = build_sample();
    root = removeNodeFromTree(root, 20);
    // 20 삭제 시, 일반적으로 successor(=25)로 대체 → inorder는 10 15 18 25 50 80
    int expect[] = {10, 15, 18, 25, 50, 80};
    expect_inorder_eq("delete root (20)", root, expect, 6);
    expect_is_bst("delete root (BST OK)", root);
    removeAll(&root);
}

static void TC_delete_root_single_node(void) {
    // 단일 노드 트리에서 root 삭제 → NULL
    BSTNode *root = NULL;
    insertBSTNode(&root, 42);
    root = removeNodeFromTree(root, 42);
    assert(root == NULL);
    printf("✅ delete single root → NULL\n");
    removeAll(&root);
}

static void TC_delete_nonexistent(void) {
    BSTNode *root = build_sample(); // 없음: 999
    root = removeNodeFromTree(root, 999); // 변화 없어야 함
    int expect[] = {10, 15, 18, 20, 25, 50, 80};
    expect_inorder_eq("delete nonexistent (999)", root, expect, 7);
    expect_is_bst("delete nonexistent (BST OK)", root);
    removeAll(&root);
}

static void TC_duplicates_ignored(void) {
    // insert가 중복 무시인지 확인 + 삭제 후 정상성
    BSTNode *root = NULL;
    int vals[] = {20, 10, 30, 20, 10, 30};
    for (int i = 0; i < 6; i++) insertBSTNode(&root, vals[i]);
    int expect_before[] = {10, 20, 30};
    expect_inorder_eq("dups ignored (before)", root, expect_before, 3);

    root = removeNodeFromTree(root, 20);
    int expect_after[] = {10, 30};
    expect_inorder_eq("dups ignored (after del 20)", root, expect_after, 2);
    expect_is_bst("dups ignored (BST OK)", root);
    removeAll(&root);
}

/************** main **************/
int main(void) {
    printf("🔹 [F5 removeNodeFromTree() 테스트 시작]\n");
    TC_delete_leaf();
    TC_delete_one_child();
    TC_delete_two_children_middle();
    TC_delete_root_two_children();
    TC_delete_root_single_node();
    TC_delete_nonexistent();
    TC_duplicates_ignored();
    printf("✅ 모든 테스트 통과\n");
    return 0;
}