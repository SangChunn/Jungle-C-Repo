#include <assert.h>
#include <stdio.h>
#include "Q4_C_SQ.c"

/************** Helpers **************/
static void build_queue_from_array(Queue *q, const int *a, int n) {
    removeAllItems(&(q->ll));
    for (int i = 0; i < n; ++i) enqueue(q, a[i]);
    assert(q->ll.size == n);
}

static void assert_queue_equals_array(const char *tag, Queue *q, const int *a, int n) {
    assert(q->ll.size == n);
    ListNode *cur = q->ll.head;
    for (int i = 0; i < n; ++i) {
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
static void test_reverse_queue(void) {
    Queue q;
    q.ll.head = NULL; q.ll.tail = NULL; q.ll.size = 0;

    printf("🔹 [Q4 reverse(Queue*) 테스트 시작]\n");

    // TC1: 빈 큐
    {
        int empty[] = {};
        build_queue_from_array(&q, empty, 0);
        reverse(&q);
        assert_queue_equals_array("TC1", &q, empty, 0);
    }

    // TC2: 단일 원소
    {
        int a[] = {42};
        int expect[] = {42};
        build_queue_from_array(&q, a, 1);
        reverse(&q);
        assert_queue_equals_array("TC2", &q, expect, 1);
    }

    // TC3: 기본 예시 (1..5) -> (5..1)
    {
        int a[] = {1,2,3,4,5};
        int expect[] = {5,4,3,2,1};
        build_queue_from_array(&q, a, 5);
        reverse(&q);
        assert_queue_equals_array("TC3", &q, expect, 5);
    }

    // TC4: 두 번 뒤집으면 원래대로
    {
        int a[] = {10,20,30,40};
        build_queue_from_array(&q, a, 4);
        reverse(&q);
        reverse(&q);
        assert_queue_equals_array("TC4", &q, a, 4);
    }

    // TC5: 0/음수 포함
    {
        int a[] = {0,-1,-2,7};
        int expect[] = {7,-2,-1,0};
        build_queue_from_array(&q, a, 4);
        reverse(&q);
        assert_queue_equals_array("TC5", &q, expect, 4);
    }

    // TC6: 중복 값
    {
        int a[] = {2,2,2,3,3};
        int expect[] = {3,3,2,2,2};
        build_queue_from_array(&q, a, 5);
        reverse(&q);
        assert_queue_equals_array("TC6", &q, expect, 5);
    }

    // TC7: 길이 10
    {
        int a[] = {1,2,3,4,5,6,7,8,9,10};
        int expect[] = {10,9,8,7,6,5,4,3,2,1};
        build_queue_from_array(&q, a, 10);
        reverse(&q);
        assert_queue_equals_array("TC7", &q, expect, 10);
    }

    // TC8: 뒤집은 뒤 enqueue/dequeue 정상 동작 확인
    {
        int a[] = {1,2,3};
        int expect_after_rev[] = {3,2,1};
        build_queue_from_array(&q, a, 3);
        reverse(&q);
        assert_queue_equals_array("TC8-step1", &q, expect_after_rev, 3);

        // dequeue 하나(=3 제거), enqueue 99 → [2,1,99]
        int x = dequeue(&q);
        assert(x == 3);
        enqueue(&q, 99);
        int expect_final[] = {2,1,99};
        assert_queue_equals_array("TC8-step2", &q, expect_final, 3);
    }

    removeAllItems(&(q.ll));
}

/************** main **************/
int main(void) {
    test_reverse_queue();
    printf("✅ Q4 reverse 테스트 통과\n");
    return 0;
}