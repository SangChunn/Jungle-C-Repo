#include <assert.h>
#include <stdio.h>
#include "Q4_E_BT.c"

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

static void run_case(const char* tag, BTNode* root, int expect_sum) {
    int got = sumOfOddNodes(root);
    if (got != expect_sum) {
        printf("❌ %s: got=%d, expect=%d\n", tag, got, expect_sum);
    } else {
        printf("✅ %s: got=%d\n", tag, got);
    }
    assert(got == expect_sum);
}

/************** Tests **************/
int main(void) {
    printf("🔹 [Q4 sumOfOddNodes() 테스트 시작]\n");

    // TC1: 빈 트리 → 합 0
    {
        BTNode* root = NULL;
        run_case("TC1 empty", root, 0);
    }

    // TC2: 단일 노드 (홀수) → 자기 자신
    {
        BTNode* root = make_node(11, NULL, NULL);
        run_case("TC2 single odd", root, 11);
        free_tree(&root);
    }

    // TC3: 단일 노드 (짝수) → 0
    {
        BTNode* root = make_node(100, NULL, NULL);
        run_case("TC3 single even", root, 0);
        free_tree(&root);
    }

    // TC4: 문제 예시 트리 → 합 131 (11 + 35 + 85)
    //        50
    //      40   60
    //    11 35 80 85
    {
        BTNode* root =
            make_node(50,
                make_node(40,
                    make_node(11, NULL, NULL),
                    make_node(35, NULL, NULL)),
                make_node(60,
                    make_node(80, NULL, NULL),
                    make_node(85, NULL, NULL)));
        run_case("TC4 sample expect=131", root, 131);
        free_tree(&root);
    }

    // TC5: 좌편향 사슬 (모두 홀수) → 합 1+3+5=9
    // 1 - 3 - 5 (left로만 연결)
    {
        BTNode* root =
            make_node(1,
                make_node(3,
                    make_node(5, NULL, NULL),
                    NULL),
                NULL);
        run_case("TC5 left-skew all odd", root, 9);
        free_tree(&root);
    }

    // TC6: 우편향 사슬 (짝/홀 섞임) → 합 0+7+0+9 = 16
    // 2 - 7 - 8 - 9 (right로만 연결)
    {
        BTNode* root =
            make_node(2, NULL,
                make_node(7, NULL,
                    make_node(8, NULL,
                        make_node(9, NULL, NULL))));
        run_case("TC6 right-skew mixed", root, 16);
        free_tree(&root);
    }

    // TC7: 음수 포함 (홀수는 음수도 포함) → (-3) + (-5) + 7 = -1
    //        -3
    //      -2   4
    //          -5  7
    {
        BTNode* root =
            make_node(-3,
                make_node(-2, NULL, NULL),
                make_node(4,
                    make_node(-5, NULL, NULL),
                    make_node(7, NULL, NULL)));
        run_case("TC7 negatives included", root, -1);
        free_tree(&root);
    }

    // TC8: 내부 노드 전부 짝수, 리프만 홀/짝 혼합 → 합 13 + 21 = 34
    //         100
    //       40    60
    //     13  8  21  14
    {
        BTNode* root =
            make_node(100,
                make_node(40,
                    make_node(13, NULL, NULL),
                    make_node(8, NULL, NULL)),
                make_node(60,
                    make_node(21, NULL, NULL),
                    make_node(14, NULL, NULL)));
        run_case("TC8 leaves odd only", root, 34);
        free_tree(&root);
    }

    printf("✅ sumOfOddNodes() 모든 테스트 통과\n");
    return 0;
}