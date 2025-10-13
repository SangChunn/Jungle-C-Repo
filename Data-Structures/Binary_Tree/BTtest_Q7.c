#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <limits.h>
#include "Q7_E_BT.c"  

// -------- 트리 빌더들 --------
static BTNode* single(int x) {
    return createBTNode(x);
}

// 문제 예시 트리
//        50
//      /    \
//     30     60
//    / \     / \
//  25  65  10  75
static BTNode* build_prompt_example(void) {
    BTNode *n50 = createBTNode(50);
    BTNode *n30 = createBTNode(30);
    BTNode *n60 = createBTNode(60);
    BTNode *n25 = createBTNode(25);
    BTNode *n65 = createBTNode(65);
    BTNode *n10 = createBTNode(10);
    BTNode *n75 = createBTNode(75);

    n50->left = n30;  n50->right = n60;
    n30->left = n25;  n30->right = n65;
    n60->left = n10;  n60->right = n75;
    return n50;
}

// 왼쪽 편향 5 -> 3 -> 1
static BTNode* build_left_skew_5_3_1(void) {
    BTNode *n5 = createBTNode(5);
    BTNode *n3 = createBTNode(3);
    BTNode *n1 = createBTNode(1);
    n5->left = n3;  n3->left = n1;
    return n5;
}

// 오른쪽 편향 1 -> 3 -> 5
static BTNode* build_right_skew_1_3_5(void) {
    BTNode *n1 = createBTNode(1);
    BTNode *n3 = createBTNode(3);
    BTNode *n5 = createBTNode(5);
    n1->right = n3;  n3->right = n5;
    return n1;
}

// 중복 값 7,7,7
static BTNode* build_all_same_7(void) {
    BTNode *n7a = createBTNode(7);
    BTNode *n7b = createBTNode(7);
    BTNode *n7c = createBTNode(7);
    n7a->left = n7b;  n7a->right = n7c;
    return n7a;
}

// 음수 포함 트리
//       -3
//      -2  4
//         -5  7
static BTNode* build_neg_mix(void) {
    BTNode *n_3 = createBTNode(-3);
    BTNode *n_2 = createBTNode(-2);
    BTNode *n4  = createBTNode(4);
    BTNode *n_5 = createBTNode(-5);
    BTNode *n7  = createBTNode(7);
    n_3->left = n_2;  n_3->right = n4;
    n4->left  = n_5;  n4->right  = n7;
    return n_3;
}

// -------- 러너/검증 --------
static void run_case(const char* tag, BTNode* root, int expect) {
    int got = smallestValue(root);
    if (got != expect) {
        printf("❌ %s: got=%d, expect=%d\n", tag, got, expect);
    } else {
        printf("✅ %s: %d\n", tag, got);
    }
    assert(got == expect);
    removeAll(&root);  // 메모리 정리
}

int main(void) {
    printf("🔹 [Q7 smallestValue() 테스트 시작]\n");

    // TC1: 문제 예시 → 10
    run_case("TC1 prompt example", build_prompt_example(), 10);

    // TC2: 단일 노드
    run_case("TC2 single 42", single(42), 42);
    run_case("TC2 single -7", single(-7), -7);

    // TC3: 왼쪽 편향 5-3-1 → 1
    run_case("TC3 left-skew 5-3-1", build_left_skew_5_3_1(), 1);

    // TC4: 오른쪽 편향 1-3-5 → 1
    run_case("TC4 right-skew 1-3-5", build_right_skew_1_3_5(), 1);

    // TC5: 전부 같은 값 7 → 7
    run_case("TC5 all same 7", build_all_same_7(), 7);

    // TC6: 음수 포함 → -5
    run_case("TC6 negatives mixed", build_neg_mix(), -5);

    // (선택) TC7: 빈 트리 처리 정책이 있다면 여기에 추가
    //  - 과제 명세에 빈 트리 호출은 보통 등장하지 않으니 생략.
    //  - 만약 구현을 INT_MAX로 하기로 했다면:
    // BTNode* empty = NULL;
    // int got = smallestValue(empty);
    // assert(got == INT_MAX);

    printf("✅ 모든 테스트 통과\n");
    return 0;
}