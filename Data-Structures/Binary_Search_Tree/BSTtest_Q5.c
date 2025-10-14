#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>   // dup, dup2, fileno
#include <string.h>

#include "Q5_F_BST.c"

#define MAX_OUT 4096

/************** 출력 캡처 유틸 **************/
static int capture_postorder_s2(BSTNode *root, char *buf, size_t bufsz) {
    int saved = dup(fileno(stdout));
    FILE *tmp = tmpfile();                 assert(tmp);
    int tfd = fileno(tmp);

    fflush(stdout);
    dup2(tfd, fileno(stdout));             // stdout → tmp

    // ---- 테스트 대상 호출 ----
    postOrderIterativeS2(root);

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

// 공백/개행/탭/콤마 무시, buf에서 정수를 순서대로 추출
static int parse_int_tokens(const char *buf, int *out, int cap) {
    int cnt = 0;
    const char *p = buf;
    while (*p) {
        while (*p==' '||*p=='\n'||*p=='\t'||*p=='\r'||*p==',') p++;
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

static void expect_sequence_eq(const char *tag, const char *buf,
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
        printf("   expect (%d): ", n);
        for (int i = 0; i < n; i++) printf("%d ", expect[i]); puts("");
    } else {
        printf("✅ %s\n", tag);
    }
    assert(ok);
}

/************** 테스트 케이스 **************/
static void TC_empty(void) {
    BSTNode *root = NULL;
    char buf[MAX_OUT];
    capture_postorder_s2(root, buf, sizeof(buf));
    int expect[] = { /* none */ };
    expect_sequence_eq("TC_empty", buf, expect, 0);
}

static void TC_single(void) {
    BSTNode *root = NULL;
    insertBSTNode(&root, 42);
    char buf[MAX_OUT];
    capture_postorder_s2(root, buf, sizeof(buf));
    int expect[] = {42};
    expect_sequence_eq("TC_single 42", buf, expect, 1);
    removeAll(&root);
}

static void TC_prompt_example(void) {
    // 문제 예: postorder = 10, 18, 15, 25, 80, 50, 20
    BSTNode *root = NULL;
    int vals[] = {20, 15, 50, 10, 18, 25, 80};
    for (int i = 0; i < 7; i++) insertBSTNode(&root, vals[i]);

    char buf[MAX_OUT];
    capture_postorder_s2(root, buf, sizeof(buf));
    int expect[] = {10, 18, 15, 25, 80, 50, 20};
    expect_sequence_eq("TC_prompt_example", buf, expect, 7);
    removeAll(&root);
}

static void TC_left_heavy(void) {
    // 10, 8, 6, 4, 2  → postorder: 2 4 6 8 10
    BSTNode *root = NULL;
    int vals[] = {10, 8, 6, 4, 2};
    for (int i = 0; i < 5; i++) insertBSTNode(&root, vals[i]);

    char buf[MAX_OUT];
    capture_postorder_s2(root, buf, sizeof(buf));
    int expect[] = {2, 4, 6, 8, 10};
    expect_sequence_eq("TC_left_heavy", buf, expect, 5);
    removeAll(&root);
}

static void TC_right_heavy(void) {
    // 5, 7, 9, 11 → postorder: 11 9 7 5
    BSTNode *root = NULL;
    int vals[] = {5, 7, 9, 11};
    for (int i = 0; i < 4; i++) insertBSTNode(&root, vals[i]);

    char buf[MAX_OUT];
    capture_postorder_s2(root, buf, sizeof(buf));
    int expect[] = {11, 9, 7, 5};
    expect_sequence_eq("TC_right_heavy", buf, expect, 4);
    removeAll(&root);
}

static void TC_mixed_complete(void) {
    // 30, 20, 40, 10, 25, 35, 50 → postorder: 10 25 20 35 50 40 30
    BSTNode *root = NULL;
    int vals[] = {30, 20, 40, 10, 25, 35, 50};
    for (int i = 0; i < 7; i++) insertBSTNode(&root, vals[i]);

    char buf[MAX_OUT];
    capture_postorder_s2(root, buf, sizeof(buf));
    int expect[] = {10, 25, 20, 35, 50, 40, 30};
    expect_sequence_eq("TC_mixed_complete", buf, expect, 7);
    removeAll(&root);
}

static void TC_ignore_duplicates(void) {
    // insertBSTNode 가 동일 값은 무시 → postorder: 10 30 20
    BSTNode *root = NULL;
    int vals[] = {20, 10, 30, 20, 10, 30};
    for (int i = 0; i < 6; i++) insertBSTNode(&root, vals[i]);

    char buf[MAX_OUT];
    capture_postorder_s2(root, buf, sizeof(buf));
    int expect[] = {10, 30, 20};
    expect_sequence_eq("TC_ignore_duplicates", buf, expect, 3);
    removeAll(&root);
}

/************** main **************/
int main(void) {
    printf("🔹 [F5 postOrderIterativeS2() 테스트 시작]\n");
    TC_empty();
    TC_single();
    TC_prompt_example();
    TC_left_heavy();
    TC_right_heavy();
    TC_mixed_complete();
    TC_ignore_duplicates();
    printf("✅ 모든 테스트 통과\n");
    return 0;
}