#include <assert.h>
#include <stdio.h>
#include "Q3_C_SQ.c"

// Helpers
static void clear_stack(Stack *s) { removeAllItems(&(s->ll)); }

static void build_stack_from_array(Stack *s, const int *a, int n) {
    clear_stack(s);
    for (int i = 0; i < n; ++i) push(s, a[i]);
    assert(s->ll.size == n);
}

static void assert_stack_equals_array(Stack *s, const int *a, int n) {
    assert(s->ll.size == n);
    ListNode *cur = s->ll.head;
    for (int i = 0; i < n; ++i) {
        assert(cur != NULL);
        assert(cur->item == a[n - 1 - i]);
        cur = cur->next;
    }
    assert(cur == NULL);
}

// tests

static void test_pairwise_consecutive(void) {
    Stack s;
    s.ll.head = NULL;
    s.ll.tail = NULL;
    s.ll.size = 0;

    printf("🔹 [Pairwise Consecutive 테스트 시작]\n");

    // ✅ TC1: 빈 스택 → true(연속성 위반 없음)
    {
        int empty[] = {};
        build_stack_from_array(&s, empty, 0);
        assert(isStackPairwiseConsecutive(&s) == 1);
    }

    // ✅ TC2: 짝수개 + 모두 연속 → true
    {
        int a[] = {1,2,3,4};  // pairs: (4,3), (2,1)
        build_stack_from_array(&s, a, 4);
        assert(isStackPairwiseConsecutive(&s) == 1);
    }

    // ✅ TC3: 짝수개 + 일부 불연속 → false
    {
        int a[] = {10,12,13,15}; // (15,13)=2 ❌
        build_stack_from_array(&s, a, 4);
        assert(isStackPairwiseConsecutive(&s) == 0);
    }

    // ✅ TC4: 홀수개 → false (조건: size odd return 0)
    {
        int odd[] = {1,2,3};
        build_stack_from_array(&s, odd, 3);
        assert(isStackPairwiseConsecutive(&s) == 0);
    }

    // ✅ TC5: 음수 포함, 짝수개 모두 연속 → true
    {
        int a[] = {-4,-3,-2,-1};
        build_stack_from_array(&s, a, 4);
        assert(isStackPairwiseConsecutive(&s) == 1);
    }

    // ✅ TC6: 음수 포함, 불연속 → false
    {
        int a[] = {-5,-3,-2,0}; // (0,-2)=2 ❌
        build_stack_from_array(&s, a, 4);
        assert(isStackPairwiseConsecutive(&s) == 0);
    }

    // ✅ TC7: 단일 원소 → false (홀수개)
    {
        int a[] = {7};
        build_stack_from_array(&s, a, 1);
        assert(isStackPairwiseConsecutive(&s) == 0);
    }

    // ✅ TC8: 순서 뒤집힘 OK (5,4), (3,2) → true
    {
        int a[] = {2,3,4,5};
        build_stack_from_array(&s, a, 4);
        assert(isStackPairwiseConsecutive(&s) == 1);
    }

    // ✅ TC9: 순서 뒤섞임 → false
    {
        int a[] = {1,4,2,3};  // (3,2)=1 OK, (4,1)=3 ❌
        build_stack_from_array(&s, a, 4);
        assert(isStackPairwiseConsecutive(&s) == 0);
    }
    removeAllItems(&(s.ll));
}
int main(void) {
    test_pairwise_consecutive();
    printf("🎉 모든 테스트 케이스 통과!\n");
    return 0;
}