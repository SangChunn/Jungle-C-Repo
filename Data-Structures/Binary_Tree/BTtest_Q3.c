#include <assert.h>
#include <stdio.h>
#include "Q3_E_BT.c"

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

static void run_case(const char* tag, BTNode* root, int expect) {
    int got = countOneChildNodes(root);
    if (got != expect) {
        printf("❌ %s: got=%d, expect=%d\n", tag, got, expect);
    } else {
        printf("✅ %s: got=%d\n", tag, got);
    }
    assert(got == expect);
}

/************** Tests **************/
int main(void) {
    printf("🔹 [Q3 countOneChildNodes() 테스트 시작]\n");

    // TC1: 빈 트리 → 0
    {
        BTNode* root = NULL;
        run_case("TC1 empty", root, 0);
    }

    // TC2: 단일 노드 → 0 (자식 없음)
    {
        BTNode* root = make_node(1, NULL, NULL);
        run_case("TC2 single node", root, 0);
        free_tree(&root);
    }

    // TC3: 예시 트리 (결과 = 2)
    // 구조:
    //         50
    //       20    60
    //     10  30    80
    //         /
    //        55
    // one-child 노드: 30(왼쪽만), 60(오른쪽만) → 2
    {
        BTNode* root =
            make_node(50,
                make_node(20,
                    make_node(10, NULL, NULL),
                    make_node(30,
                        make_node(55, NULL, NULL),
                        NULL)),
                make_node(60,
                    NULL,
                    make_node(80, NULL, NULL)));
        run_case("TC3 sample expect=2", root, 2);
        free_tree(&root);
    }

    // TC4: 좌편향 사슬 (노드 5개) → one-child = 4
    // 1 - 2 - 3 - 4 - 5 (모두 왼쪽으로만)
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
        run_case("TC4 left-skew 5 nodes", root, 4);
        free_tree(&root);
    }

    // TC5: 우편향 사슬 (노드 3개) → one-child = 2
    // 10 - 20 - 30 (모두 오른쪽으로만)
    {
        BTNode* root =
            make_node(10, NULL,
                make_node(20, NULL,
                    make_node(30, NULL, NULL)));
        run_case("TC5 right-skew 3 nodes", root, 2);
        free_tree(&root);
    }

    // TC6: 모든 내부 노드가 두 자식 → one-child = 0
    //        4
    //      2   6
    //     1 3 5 7
    {
        BTNode* root =
            make_node(4,
                make_node(2,
                    make_node(1, NULL, NULL),
                    make_node(3, NULL, NULL)),
                make_node(6,
                    make_node(5, NULL, NULL),
                    make_node(7, NULL, NULL)));
        run_case("TC6 full binary tree", root, 0);
        free_tree(&root);
    }

    // TC7: 혼합형 (여러 개의 one-child)
    //        8
    //      3    9
    //     1 4
    //         6
    //        /
    //       5
    // one-child: 4(오른쪽만6), 6(왼쪽만5), 9(자식 없음 → X), 3(두 자식 → X), 8(두 자식 → X), 1(리프 → X), 5(리프 → X)
    // → 2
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
        run_case("TC7 mixed expect=2", root, 2);
        free_tree(&root);
    }

    // TC8: 루트만 한 자식, 아래는 완전 → one-child = 1
    //       100
    //      /
    //    50
    //   /  \
    //  20  70
    {
        BTNode* root =
            make_node(100,
                make_node(50,
                    make_node(20, NULL, NULL),
                    make_node(70, NULL, NULL)),
                NULL);
        run_case("TC8 root one-child only", root, 1);
        free_tree(&root);
    }

    printf("✅ countOneChildNodes() 모든 테스트 통과\n");
    return 0;
}