#include <assert.h>
#include <stdio.h>
#include "Q1_E_BT.c"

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

static void run_case(const char* tag, BTNode* t1, BTNode* t2, int expect_identical) {
    int got = identical(t1, t2);
    if (got != expect_identical) {
        printf("❌ %s: got=%d, expect=%d\n", tag, got, expect_identical);
    } else {
        printf("✅ %s: got=%d\n", tag, got);
    }
    assert(got == expect_identical);
}

/************** Tests **************/
int main(void) {
    printf("🔹 [Q1 identical() 테스트 시작]\n");

    // TC1: 둘 다 NULL → identical = 1
    {
        BTNode *a = NULL, *b = NULL;
        run_case("TC1 both NULL", a, b, 1);
    }

    // TC2: 한쪽만 NULL → identical = 0
    {
        BTNode *a = make_node(1, NULL, NULL);
        BTNode *b = NULL;
        run_case("TC2 one NULL", a, b, 0);
        free_tree(&a);
    }

    // TC3: 단일 노드, 값 동일 → 1
    {
        BTNode *a = make_node(7, NULL, NULL);
        BTNode *b = make_node(7, NULL, NULL);
        run_case("TC3 single equal", a, b, 1);
        free_tree(&a);
        free_tree(&b);
    }

    // TC4: 단일 노드, 값 다름 → 0
    {
        BTNode *a = make_node(7, NULL, NULL);
        BTNode *b = make_node(9, NULL, NULL);
        run_case("TC4 single diff value", a, b, 0);
        free_tree(&a);
        free_tree(&b);
    }

    // TC5: 예시 트리 (inorder: 1 3 2 5 4 7 8) 두 개 동일 → 1
    {
        // tree1
        BTNode* t1 =
            make_node(5,
                make_node(3,
                    make_node(1, NULL, NULL),
                    make_node(2, NULL, NULL)),
                make_node(7,
                    make_node(4, NULL, NULL),
                    make_node(8, NULL, NULL)));

        // tree2 (동일)
        BTNode* t2 =
            make_node(5,
                make_node(3,
                    make_node(1, NULL, NULL),
                    make_node(2, NULL, NULL)),
                make_node(7,
                    make_node(4, NULL, NULL),
                    make_node(8, NULL, NULL)));

        run_case("TC5 sample identical", t1, t2, 1);
        free_tree(&t1);
        free_tree(&t2);
    }

    // TC6: 구조 동일, 값 한 군데만 다름 → 0
    {
        BTNode* t1 =
            make_node(5,
                make_node(3,
                    make_node(1, NULL, NULL),
                    make_node(2, NULL, NULL)),
                make_node(7,
                    make_node(4, NULL, NULL),
                    make_node(8, NULL, NULL)));

        BTNode* t2 =
            make_node(5,
                make_node(3,
                    make_node(1, NULL, NULL),
                    make_node(2, NULL, NULL)),
                make_node(7,
                    make_node(4, NULL, NULL),
                    make_node(9, NULL, NULL))); // <- 8 대신 9

        run_case("TC6 same shape diff value", t1, t2, 0);
        free_tree(&t1);
        free_tree(&t2);
    }

    // TC7: 값 구성은 같아도 구조 다름 → 0
    {
        // 왼쪽 사다리형
        BTNode* t1 =
            make_node(5,
                make_node(3,
                    make_node(1, NULL, NULL),
                    NULL),
                make_node(7, NULL, NULL));

        // 오른쪽에 1을 배치 (구조 다르게)
        BTNode* t2 =
            make_node(5,
                make_node(3, NULL, NULL),
                make_node(7,
                    make_node(1, NULL, NULL),
                    NULL));

        run_case("TC7 same values different shape", t1, t2, 0);
        free_tree(&t1);
        free_tree(&t2);
    }

    // TC8: 더 깊은 왼쪽 편향 트리 동일 → 1
    {
        BTNode* t1 =
            make_node(4,
                make_node(3,
                    make_node(2,
                        make_node(1, NULL, NULL),
                        NULL),
                    NULL),
                NULL);

        BTNode* t2 =
            make_node(4,
                make_node(3,
                    make_node(2,
                        make_node(1, NULL, NULL),
                        NULL),
                    NULL),
                NULL);

        run_case("TC8 left-skew identical", t1, t2, 1);
        free_tree(&t1);
        free_tree(&t2);
    }

    // TC9: 중복 값 존재, 구조 동일 → 1
    {
        BTNode* t1 =
            make_node(2,
                make_node(2,
                    make_node(2, NULL, NULL),
                    NULL),
                make_node(2, NULL, NULL));

        BTNode* t2 =
            make_node(2,
                make_node(2,
                    make_node(2, NULL, NULL),
                    NULL),
                make_node(2, NULL, NULL));

        run_case("TC9 duplicates same shape", t1, t2, 1);
        free_tree(&t1);
        free_tree(&t2);
    }

    // TC10: 중복 값이지만 구조 다름 → 0
    {
        BTNode* t1 =
            make_node(2,
                make_node(2,
                    make_node(2, NULL, NULL),
                    NULL),
                make_node(2, NULL, NULL));

        BTNode* t2 =
            make_node(2,
                make_node(2, NULL, NULL),
                make_node(2,
                    make_node(2, NULL, NULL),
                    NULL));

        run_case("TC10 duplicates different shape", t1, t2, 0);
        free_tree(&t1);
        free_tree(&t2);
    }

    printf("✅ identical() 모든 테스트 통과\n");
    return 0;
}