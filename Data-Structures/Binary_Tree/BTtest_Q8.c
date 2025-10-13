#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>   // dup, dup2, fileno
#include <string.h>
#include "Q8_E_BT.c"  

#define MAX_OUT 4096

/************** 캡처 & 파싱 유틸 **************/
static int capture_print(BTNode *root, char *buf, size_t bufsz) {
    int saved = dup(fileno(stdout));
    FILE *tmp = tmpfile();                 assert(tmp);
    int tfd = fileno(tmp);

    fflush(stdout);
    dup2(tfd, fileno(stdout));             // stdout → tmp

    // ---- 테스트 대상 호출 ----
    hasGreatGrandchild(root);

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

// 공백 기준으로 buf에서 int들만 추출
static int parse_int_tokens(const char *buf, int *out, int cap) {
    int cnt = 0;
    const char *p = buf;
    while (*p) {
        while (*p==' '||*p=='\n'||*p=='\t'||*p=='\r') p++;
        if (!*p) break;
        int val, off = 0;
        if (sscanf(p, "%d%n", &val, &off) == 1) {
            if (cnt < cap) out[cnt++] = val;
            p += off;
        } else {
            p++;
        }
    }
    return cnt;
}

static int cmp_int(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

static void expect_output_set_eq(const char *tag, const char *buf,
                                 const int *expect, int n) {
    int got[256];
    int g = parse_int_tokens(buf, got, 256);

    qsort(got, g, sizeof(int), cmp_int);
    int *exp = NULL;
    if (n > 0) {
        exp = (int*)malloc(sizeof(int)*n); assert(exp);
        memcpy(exp, expect, sizeof(int)*n);
        qsort(exp, n, sizeof(int), cmp_int);
    }

    int ok = (g == n);
    for (int i = 0; ok && i < n; i++)
        if (got[i] != exp[i]) ok = 0;

    if (!ok) {
        printf("❌ %s\n", tag);
        printf("   got (%d):   ", g);
        for (int i = 0; i < g; i++) printf("%d ", got[i]); puts("");
        printf("   expect (%d): ", n);
        for (int i = 0; i < n; i++) printf("%d ", exp ? exp[i] : 0); puts("");
    } else {
        printf("✅ %s\n", tag);
    }
    assert(ok);
    if (exp) free(exp);
}

/************** 트리 빌더 **************/
// 문제 예시 트리 (숫자는 설명의 값과 동일하게 구성)
//           50
//         /     \
//       30       60
//      /  \     /  \
//    25   65  10   75
//         /              \
//        20               15
static BTNode* build_prompt_example(void) {
    BTNode *n50 = createBTNode(50);
    BTNode *n30 = createBTNode(30);
    BTNode *n60 = createBTNode(60);
    BTNode *n25 = createBTNode(25);
    BTNode *n65 = createBTNode(65);
    BTNode *n10 = createBTNode(10);
    BTNode *n75 = createBTNode(75);
    BTNode *n20 = createBTNode(20);
    BTNode *n15 = createBTNode(15);

    n50->left = n30;  n50->right = n60;
    n30->left = n25;  n30->right = n65;
    n65->left = n20;
    n60->left = n10;  n60->right = n75;
    n75->right = n15;
    return n50;
}

// 깊이 3 미만 → 누구도 증손 없음
//      1
//     / \
//    2   3
static BTNode* build_shallow(void) {
    BTNode *n1 = createBTNode(1);
    n1->left = createBTNode(2);
    n1->right = createBTNode(3);
    return n1;
}

// 일렬로 4개 (루트만 증손 보유: 거리 3)
//  4-3-2-1 (left chain)
static BTNode* build_chain4(void) {
    BTNode *n4 = createBTNode(4);
    BTNode *n3 = createBTNode(3);
    BTNode *n2 = createBTNode(2);
    BTNode *n1 = createBTNode(1);
    n4->left = n3; n3->left = n2; n2->left = n1;
    return n4;
}

// 일렬로 5개 (루트와 둘째 노드가 증손 보유: 거리 4와 3)
//  5-4-3-2-1 (left chain)
static BTNode* build_chain5(void) {
    BTNode *n5 = createBTNode(5);
    BTNode *n4 = createBTNode(4);
    BTNode *n3 = createBTNode(3);
    BTNode *n2 = createBTNode(2);
    BTNode *n1 = createBTNode(1);
    n5->left = n4; n4->left = n3; n3->left = n2; n2->left = n1;
    return n5;
}

// 완전 이진트리 높이 3 (루트만 증손 보유)
//          8
//       4     12
//     2  6  10  14
//    1 3 5 7 9 11 13 15
static BTNode* build_perfect_height3(void) {
    BTNode* n[16];
    for (int i=1;i<=15;i++) n[i] = createBTNode(i);
    n[8]->left=n[4]; n[8]->right=n[12];
    n[4]->left=n[2]; n[4]->right=n[6];
    n[12]->left=n[10]; n[12]->right=n[14];
    n[2]->left=n[1]; n[2]->right=n[3];
    n[6]->left=n[5]; n[6]->right=n[7];
    n[10]->left=n[9]; n[10]->right=n[11];
    n[14]->left=n[13]; n[14]->right=n[15];
    return n[8];
}

/************** 테스트 케이스 **************/
static void TC_empty(void) {
    BTNode *root = NULL;
    char buf[MAX_OUT];
    capture_print(root, buf, sizeof(buf));
    int expect[] = { /* none */ };
    expect_output_set_eq("TC_empty (no output)", buf, expect, 0);
}

static void TC_prompt_example(void) {
    BTNode *root = build_prompt_example();
    char buf[MAX_OUT];
    capture_print(root, buf, sizeof(buf));
    int expect[] = {50};   // 문제 예시: 50만 증손 보유
    expect_output_set_eq("TC_prompt_example", buf, expect, 1);
    removeAll(&root);
}

static void TC_shallow_none(void) {
    BTNode *root = build_shallow();
    char buf[MAX_OUT];
    capture_print(root, buf, sizeof(buf));
    int expect[] = { };
    expect_output_set_eq("TC_shallow_none", buf, expect, 0);
    removeAll(&root);
}

static void TC_chain4_root_only(void) {
    BTNode *root = build_chain4();
    char buf[MAX_OUT];
    capture_print(root, buf, sizeof(buf));
    int expect[] = {4};  // 루트(4)만 증손 보유
    expect_output_set_eq("TC_chain4_root_only", buf, expect, 1);
    removeAll(&root);
}

static void TC_chain5_two_nodes(void) {
    BTNode *root = build_chain5();
    char buf[MAX_OUT];
    capture_print(root, buf, sizeof(buf));
    int expect[] = {5,4};  // 루트(5), 둘째(4) 모두 증손 보유
    expect_output_set_eq("TC_chain5_two_nodes", buf, expect, 2);
    removeAll(&root);
}

static void TC_perfect_height3_root_only(void) {
    BTNode *root = build_perfect_height3();
    char buf[MAX_OUT];
    capture_print(root, buf, sizeof(buf));
    int expect[] = {8};   // 루트만 증손 보유
    expect_output_set_eq("TC_perfect_height3_root_only", buf, expect, 1);
    removeAll(&root);
}

/************** 메인 **************/
int main(void) {
    printf("🔹 [Q8 hasGreatGrandchild() 테스트 시작]\n");
    TC_empty();
    TC_prompt_example();
    TC_shallow_none();
    TC_chain4_root_only();
    TC_chain5_two_nodes();
    TC_perfect_height3_root_only();
    printf("✅ 모든 테스트 통과\n");
    return 0;
} 