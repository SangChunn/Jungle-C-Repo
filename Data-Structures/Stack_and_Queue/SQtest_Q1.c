#include <assert.h>
#include <stdio.h>
#include "Q1_C_SQ.c"  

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

/******************* Q1: Queue 테스트 *******************/
static void test_queue(void) {
    LinkedList ll = (LinkedList){0};
    Queue q = (Queue){0};

    printf("🔹 [Queue 테스트 시작]\n");

    // TC1: 빈 리스트 → 큐 생성 → 빈 큐
    {
        int empty[] = {};
        build_list_from_array(&ll, empty, 0);
        removeAllItemsFromQueue(&q);
        createQueueFromLinkedList(&ll, &q);
        assert_list_equals_array(&(q.ll), empty, 0);
    }

    // TC2: [1,2,3,4,5] → [1,2,3,4,5]
    {
        int a[] = {1,2,3,4,5};
        build_list_from_array(&ll, a, 5);
        removeAllItemsFromQueue(&q);
        createQueueFromLinkedList(&ll, &q);
        int expect_build[] = {1,2,3,4,5};
        assert_list_equals_array(&(q.ll), expect_build, 5);
    }

    // TC3: 홀수 제거 → [2,4]
    {
        removeOddValues(&q);
        int expect_after[] = {2,4};
        assert_list_equals_array(&(q.ll), expect_after, 2);
    }

    // TC4: 모두 홀수 → 전부 제거 → 빈 큐
    {
        int odd[] = {1,3,5,7};
        build_list_from_array(&ll, odd, 4);
        removeAllItemsFromQueue(&q);
        createQueueFromLinkedList(&ll, &q);
        removeOddValues(&q);
        int empty[] = {};
        assert_list_equals_array(&(q.ll), empty, 0);
    }

    // TC5: 0, 음수 포함 → 짝수와 0만 남음
    {
        int mix[] = {0, -1, -2, -3, -4};
        build_list_from_array(&ll, mix, 5);
        removeAllItemsFromQueue(&q);
        createQueueFromLinkedList(&ll, &q);
        removeOddValues(&q);
        int expect[] = {0, -2, -4};
        assert_list_equals_array(&(q.ll), expect, 3);
    }

    removeAllItemsFromQueue(&q);
    removeAllItems(&ll);
}
int main(void){
    test_queue();
    printf("✅ Queue 테스트 통과!\n");
    return 0;
}