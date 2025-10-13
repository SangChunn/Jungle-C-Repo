#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>   // dup, dup2, fileno
#include <string.h>
#include "Q6_E_BT.c"  

#define MAX_OUT 4096

/************** 캡처 & 검증 유틸 **************/
// stdout을 tmpfile로 리다이렉트 → 함수 호출 → 출력 읽기 → 복원
static int capture_print(BTNode *root, int m, char *buf, size_t bufsz) {
    int saved = dup(fileno(stdout));
    FILE *tmp = tmpfile();
    assert(tmp && "tmpfile failed");
    int tfd = fileno(tmp);

    fflush(stdout);
    dup2(tfd, fileno(stdout));          // stdout → tmp 로 리다이렉트

    // ---- 테스트 대상 호출 ----
    printSmallerValues(root, m);

    fflush(stdout);
    fseek(tmp, 0, SEEK_SET);
    size_t nread = fread(buf, 1, bufsz - 1, tmp);
    buf[nread] = '\0';

    // stdout 복원
    dup2(saved, fileno(stdout));
    close(saved);
    fclose(tmp);
    return (int)nread;
}

// 공백 기반으로 buf에서 int 들만 추출해서 out[]에 저장, 개수 반환
static int parse_int_tokens(const char *buf, int *out, int cap) {
    int cnt = 0;
    const char *p = buf;
    while (*p) {
        // 공백 스킵
        while (*p && (*p==' ' || *p=='\n' || *p=='\t' || *p=='\r')) p++;
        if (!*p) break;

        // 정수 파싱 (부호/숫자)
        int val, off = 0;
        if (sscanf(p, "%d%n", &val, &off) == 1) {
            if (cnt < cap) out[cnt++] = val;
            p += off;
        } else {
            // 숫자 아닌 토큰이면 한 글자 이동
            p++;
        }
    }
    return cnt;
}

// 실제 출력(토큰들)과 기대 배열 비교
static void expect_output_eq(const char *tag, const char *buf,
                             const int *expect, int n) {
    int got[256];
    int g = parse_int_tokens(buf, got, 256);

    int ok = (g == n);
    for (int i = 0; ok && i < n; i++) {
        if (got[i] != expect[i]) ok = 0;
    }

    if (!ok) {
        printf("❌ %s\n", tag);
        printf("   got (%d):   ", g);
        for (int i = 0; i < g; i++) printf("%d ", got[i]); puts("");
        printf("   expect (%d):", n);
        for (int i = 0; i < n; i++) printf("%d ", expect[i]); puts("");
    } else {
        printf("✅ %s\n", tag);
    }
    assert(ok);
}

/************** 트리 빌더 **************/
//        50
//      30   60
//    25 65 10 75
static BTNode* build_sample_prompt_tree(void) {
    BTNode *n50 = createBTNode(50);
    BTNode *n30 = createBTNode(30);
    BTNode *n60 = createBTNode(60);
    BTNode *n25 = createBTNode(25);
    BTNode *n65 = createBTNode(65);
    BTNode *n10 = createBTNode(10);
    BTNode *n75 = createBTNode(75);

    n50->left = n30;     n50->right = n60;
    n30->left = n25;     n30->right = n65;
    n60->left = n10;     n60->right = n75;
    return n50;
}

// 좌편향 3-2-1
static BTNode* build_left_skew(void) {
    BTNode *n3 = createBTNode(3);
    BTNode *n2 = createBTNode(2);
    BTNode *n1 = createBTNode(1);
    n3->left = n2; n2->left = n1;
    return n3;
}

// 우편향 2-7-8-9 (right-only)
static BTNode* build_right_skew(void) {
    BTNode *n2 = createBTNode(2);
    BTNode *n7 = createBTNode(7);
    BTNode *n8 = createBTNode(8);
    BTNode *n9 = createBTNode(9);
    n2->right = n7; n7->right = n8; n8->right = n9;
    return n2;
}

// 음수/중복 섞인 트리
//       -3
//      -2  4
//         -5  7
static BTNode* build_neg_mix(void) {
    BTNode *n_3 = createBTNode(-3);
    BTNode *n_2 = createBTNode(-2);
    BTNode *n4  = createBTNode(4);
    BTNode *n_5 = createBTNode(-5);
    BTNode *n7  = createBTNode(7);
    n_3->left = n_2; n_3->right = n4;
    n4->left = n_5;  n4->right = n7;
    return n_3;
}

/************** 테스트 케이스 **************/
static void TC_empty(void) {
    BTNode *root = NULL;
    char buf[MAX_OUT];
    capture_print(root, 55, buf, sizeof(buf));
    int expect[] = { /* empty */ };
    expect_output_eq("TC_empty", buf, expect, 0);
}

static void TC_prompt_example(void) {
    BTNode *root = build_sample_prompt_tree();
    char buf[MAX_OUT];
    capture_print(root, 55, buf, sizeof(buf));
    // 샘플 출력: 50 30 25 10 (📌 문제 서술대로 preorder 필터일 때의 순서)
    int expect[] = {50, 30, 25, 10};
    expect_output_eq("TC_prompt_example m=55", buf, expect, 4);
    removeAll(&root);
}

static void TC_all_less(void) {
    // 2(root) 1(left) 3(right), m=100 → 2 1 3 (preorder)
    BTNode *root = createBTNode(2);
    root->left = createBTNode(1);
    root->right = createBTNode(3);
    char buf[MAX_OUT];
    capture_print(root, 100, buf, sizeof(buf));
    int expect[] = {2,1,3};
    expect_output_eq("TC_all_less m=100", buf, expect, 3);
    removeAll(&root);
}

static void TC_none_less(void) {
    // 모두 m보다 크거나 같음 → 출력 없음
    BTNode *root = createBTNode(10);
    root->left = createBTNode(20);
    root->right = createBTNode(30);
    char buf[MAX_OUT];
    capture_print(root, 10, buf, sizeof(buf)); // '< m' 기준이면 10은 미포함
    int expect[] = { };
    expect_output_eq("TC_none_less m=10", buf, expect, 0);
    removeAll(&root);
}

static void TC_left_skew(void) {
    // 3-2-1, m=3 → 2 1
    BTNode *root = build_left_skew();
    char buf[MAX_OUT];
    capture_print(root, 3, buf, sizeof(buf));
    int expect[] = {2,1};
    expect_output_eq("TC_left_skew m=3", buf, expect, 2);
    removeAll(&root);
}

static void TC_right_skew(void) {
    // 2-7-8-9 (right-only), m=9 → 2 7 8
    BTNode *root = build_right_skew();
    char buf[MAX_OUT];
    capture_print(root, 9, buf, sizeof(buf));
    int expect[] = {2,7,8};
    expect_output_eq("TC_right_skew m=9", buf, expect, 3);
    removeAll(&root);
}

static void TC_negative_mixed(void) {
    //       -3
    //      -2  4
    //         -5  7
    // m = 0 → 출력: -3 -2 -5 (preorder)
    BTNode *root = build_neg_mix();
    char buf[MAX_OUT];
    capture_print(root, 0, buf, sizeof(buf));
    int expect[] = {-3, -2, -5};
    expect_output_eq("TC_negative_mixed m=0", buf, expect, 3);
    removeAll(&root);
}

int main(void) {
    printf("🔹 [Q6 printSmallerValues() 테스트 시작]\n");
    TC_empty();
    TC_prompt_example();
    TC_all_less();
    TC_none_less();
    TC_left_skew();
    TC_right_skew();
    TC_negative_mixed();
    printf("✅ 모든 테스트 통과\n");
    return 0;
}