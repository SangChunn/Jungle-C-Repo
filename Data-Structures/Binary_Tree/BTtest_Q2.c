#include <assert.h>
#include <stdio.h>
#include "Q2_E_BT.c"

/************** Helpers **************/
static BTNode* make_node(int item, BTNode* L, BTNode* R) {
    BTNode* n = createBTNode(item);
    n->left = L;
    n->right = R;
    return n;
}

static void free_tree(BTNode** root) {
    removeAll(root);
}

static void run_case(const char* tag, BTNode* root, int expect_height) {
    int got = maxHeight(root);
    if (got != expect_height) {
        printf("❌ %s: got=%d, expect=%d\n", tag, got, expect_height);
    } else {
        printf("✅ %s: got=%d\n", tag, got);
    }
    assert(got == expect_height);
}

/************** Tests **************/
int main(void) {
    printf("🔹 [Q2 maxHeight() 테스트 시작]\n");

    // TC1: 빈 트리 → -1
    {
        BTNode* root = NULL;
        run_case("TC1 empty", root, -1);
        // (free 필요 없음)
    }

    // TC2: 단일 노드 → 0
    {
        BTNode* root = make_node(42, NULL, NULL);
        run_case("TC2 single node", root, 0);
        free_tree(&root);
    }

    // TC3: 예시 트리 (1,2,3,4,5,6,7) → 2
    // 구조:      4
    //          2   6
    //         1 3 5 7
    {
        BTNode* root =
            make_node(4,
                make_node(2,
                    make_node(1, NULL, NULL),
                    make_node(3, NULL, NULL)),
                make_node(6,
                    make_node(5, NULL, NULL),
                    make_node(7, NULL, NULL)));
        run_case("TC3 sample height=2", root, 2);
        free_tree(&root);
    }

    // TC4: 좌편향 사슬(노드 5개) → 높이 4
    // 1-2-3-4-5 (left로만 연결)
    {
        BTNode* root =
            make_node(1,
                make_node(2,
                    make_node(3,
                        make_node(4,
                            make_node(5, NULL, NULL),
                            NULL),
                        NULL),
                    NULL),
                NULL);
        run_case("TC4 left-skew height=4", root, 4);
        free_tree(&root);
    }

    // TC5: 우편향 사슬(노드 3개) → 높이 2
    // 10-20-30 (right로만 연결)
    {
        BTNode* root =
            make_node(10, NULL,
                make_node(20, NULL,
                    make_node(30, NULL, NULL)));
        run_case("TC5 right-skew height=2", root, 2);
        free_tree(&root);
    }

    // TC6: 한쪽이 더 깊은 비정형 트리
    //        8
    //      3    9
    //     1 4
    //         6
    //        /
    //       5
    // 최장 경로: 8-3-4-6-5 → 링크 4
    {
        BTNode* root =
            make_node(8,
                make_node(3,
                    make_node(1, NULL, NULL),
                    make_node(4,
                        NULL,
                        make_node(6,
                            make_node(5, NULL, NULL),
                            NULL))),
                make_node(9, NULL, NULL));
        run_case("TC6 unbalanced height=4", root, 4);
        free_tree(&root);
    }

    // TC7: 자식 한쪽만 있는 루트 → 높이 1
    {
        BTNode* root =
            make_node(100,
                make_node(200, NULL, NULL),
                NULL);
        run_case("TC7 root with single left child", root, 1);
        free_tree(&root);
    }

    printf("✅ maxHeight() 모든 테스트 통과\n");
    return 0;
}