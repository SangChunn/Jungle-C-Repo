#include <assert.h>
#include <stdio.h>
#include "Q6_C_SQ.c"

/************** Helpers **************/
static void build_stack_from_array_top_left(Stack *s, const int *a, int n) {
    removeAllItems(&(s->ll));
    for (int i = n - 1; i >= 0; --i) {
        push(s, a[i]);
    }
    assert(s->ll.size == n);
}

static void assert_stack_equals_array_top_left(const char *tag, Stack *s, const int *a, int n) {
    assert(s->ll.size == n);
    ListNode *cur = s->ll.head;
    for (int i = 0; i < n; ++i) {
        if (!cur) {
            printf("❌ %s: shorter than expected at i=%d\n", tag, i);
        }
        assert(cur != NULL);
        if (cur->item != a[i]) {
            printf("❌ %s: index %d mismatch: got %d, expect %d\n", tag, i, cur->item, a[i]);
        }
        assert(cur->item == a[i]);
        cur = cur->next;
    }
    assert(cur == NULL);
}

/************** Tests **************/
static void test_remove_until(void) {
    Stack s;
    s.ll.head = NULL; s.ll.size = 0;

    printf("🔹 [Q6 removeUntil(Stack*, value) 테스트 시작]\n");

    // TC1: 빈 스택 → 호출해도 그대로 빈 스택
    {
        int empty[] = {};
        build_stack_from_array_top_left(&s, empty, 0);
        removeUntil(&s, 999);
        assert_stack_equals_array_top_left("TC1", &s, empty, 0);
    }

    // TC2: 예시1 — (1,2,3,4,5,6,7), value=4 → (4,5,6,7)
    {
        int a[] = {1,2,3,4,5,6,7};          // top=1 ... bottom=7
        int expect[] = {4,5,6,7};
        build_stack_from_array_top_left(&s, a, 7);
        removeUntil(&s, 4);
        assert_stack_equals_array_top_left("TC2", &s, expect, 4);
    }

    // TC3: 예시2 — (10,20,15,25,5), value=15 → (15,25,5)
    {
        int a[] = {10,20,15,25,5};
        int expect[] = {15,25,5};
        build_stack_from_array_top_left(&s, a, 5);
        removeUntil(&s, 15);
        assert_stack_equals_array_top_left("TC3", &s, expect, 3);
    }

    // TC4: top이 이미 value → 변화 없음
    {
        int a[] = {42, 7, 8};
        int expect[] = {42, 7, 8};
        build_stack_from_array_top_left(&s, a, 3);
        removeUntil(&s, 42);
        assert_stack_equals_array_top_left("TC4", &s, expect, 3);
    }

    // TC5: value가 맨 바닥에 있을 때 → 바닥만 남음
    {
        int a[] = {9,8,7};       // top=9, then 8, bottom=7
        int expect[] = {7};
        build_stack_from_array_top_left(&s, a, 3);
        removeUntil(&s, 7);
        assert_stack_equals_array_top_left("TC5", &s, expect, 1);
    }

    // TC6: value가 존재하지 않음 → 전부 pop되어 빈 스택
    {
        int a[] = {5,4,3};
        int expect[] = {};
        build_stack_from_array_top_left(&s, a, 3);
        removeUntil(&s, 99);
        assert_stack_equals_array_top_left("TC6", &s, expect, 0);
    }

    // TC7: 중복 value — 첫 번째(가장 top에 가까운) value에서 멈춤
    {
        int a[] = {3,4,4,5};    
        int expect[] = {4,4,5};  
        build_stack_from_array_top_left(&s, a, 4);
        removeUntil(&s, 4);
        assert_stack_equals_array_top_left("TC7", &s, expect, 3);
    }

    // TC8: 0/음수 혼합
    {
        int a[] = {0, -1, -2, -3};
        int expect[] = {-2, -3};   
        build_stack_from_array_top_left(&s, a, 4);
        removeUntil(&s, -2);
        assert_stack_equals_array_top_left("TC8", &s, expect, 2);
    }

    removeAllItems(&(s.ll));
}

/************** main **************/
int main(void) {
    test_remove_until();
    printf("✅ Q6 removeUntil 테스트 통과\n");
    return 0;
}