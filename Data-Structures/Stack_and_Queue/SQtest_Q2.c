#include <assert.h>
#include <stdio.h>
#include "Q2_C_SQ.c"   

/******************* Helpers *******************/
static void build_list_from_array(LinkedList *ll, const int *a, int n) {
    removeAllItems(ll);
    for (int i = 0; i < n; i++) insertNode(ll, ll->size, a[i]);
    assert(ll->size == n);
}

static void assert_list_equals_array(LinkedList *ll, const int *a, int n) {
    assert(ll->size == n);
    ListNode *cur = ll->head;
    for (int i = 0; i < n; i++) {
        assert(cur != NULL);
        assert(cur->item == a[i]);
        cur = cur->next;
    }
    assert(cur == NULL);
}

/******************* Q2: Stack 테스트 *******************/
static void test_stack(void) {
    LinkedList ll = (LinkedList){0};
    Stack s = (Stack){0};

    printf("🔹 [Stack 테스트 시작]\n");

    // TC1: 빈 리스트 → 스택 생성 → 빈 스택
    {
        int empty[] = {};
        build_list_from_array(&ll, empty, 0);
        removeAllItemsFromStack(&s);
        createStackFromLinkedList(&ll, &s);
        assert_list_equals_array(&(s.ll), empty, 0);
    }

    // TC2: [1,2,3,4,5] → 스택(top→bottom) = [5,4,3,2,1]
    {
        int a[] = {1,2,3,4,5};
        build_list_from_array(&ll, a, 5);
        removeAllItemsFromStack(&s);
        createStackFromLinkedList(&ll, &s);
        int expect_build[] = {5,4,3,2,1};
        assert_list_equals_array(&(s.ll), expect_build, 5);
    }

    // TC3: 짝수 제거 → [5,3,1] (top→bottom)
    {
        removeEvenValues(&s);
        int expect_after[] = {5,3,1};
        assert_list_equals_array(&(s.ll), expect_after, 3);
    }

    // TC4: 모두 짝수 → 전부 제거 → 빈 스택
    {
        int even_only[] = {2,4,6,8};
        build_list_from_array(&ll, even_only, 4);
        removeAllItemsFromStack(&s);
        createStackFromLinkedList(&ll, &s);
        int expect_build[] = {8,6,4,2};
        assert_list_equals_array(&(s.ll), expect_build, 4);

        removeEvenValues(&s);
        int empty[] = {};
        assert_list_equals_array(&(s.ll), empty, 0);
    }

    // TC5: 모두 홀수 → 변화 없음
    {
        int odd_only[] = {1,3,5,7};
        build_list_from_array(&ll, odd_only, 4);
        removeAllItemsFromStack(&s);
        createStackFromLinkedList(&ll, &s);
        int expect_build[] = {7,5,3,1};
        assert_list_equals_array(&(s.ll), expect_build, 4);

        removeEvenValues(&s);
        assert_list_equals_array(&(s.ll), expect_build, 4);
    }

    // TC6: 0과 음수 포함 → 짝수,0 제거 후 [-3,-1] 남음
    {
        int mix[] = {0, -1, -2, -3, -4};
        build_list_from_array(&ll, mix, 5);
        removeAllItemsFromStack(&s);
        createStackFromLinkedList(&ll, &s);
        int expect_build[] = {-4,-3,-2,-1,0};
        assert_list_equals_array(&(s.ll), expect_build, 5);

        removeEvenValues(&s);
        int expect_after[] = {-3,-1};
        assert_list_equals_array(&(s.ll), expect_after, 2);
    }

    // TC7: 단일 원소(짝수/홀수)
    {
        int one[] = {42};
        build_list_from_array(&ll, one, 1);
        removeAllItemsFromStack(&s);
        createStackFromLinkedList(&ll, &s);
        int expect_build[] = {42};
        assert_list_equals_array(&(s.ll), expect_build, 1);

        removeEvenValues(&s);
        int empty[] = {};
        assert_list_equals_array(&(s.ll), empty, 0);

        int one2[] = {13};
        build_list_from_array(&ll, one2, 1);
        removeAllItemsFromStack(&s);
        createStackFromLinkedList(&ll, &s);
        int expect_build2[] = {13};
        assert_list_equals_array(&(s.ll), expect_build2, 1);

        removeEvenValues(&s);
        assert_list_equals_array(&(s.ll), expect_build2, 1);
    }

    removeAllItemsFromStack(&s);
    removeAllItems(&ll);
}
int main(void) {
    test_stack();  
    printf("🎉 모든 Stack 테스트 통과!\n");
    return 0;
}