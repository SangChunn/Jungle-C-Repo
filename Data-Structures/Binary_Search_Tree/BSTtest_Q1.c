#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <unistd.h>   // dup, dup2, fileno
#include <string.h>

#include "Q1_F_BST.c"

// ---------- 출력 캡처 유틸 ----------
#define MAX_OUT 4096

static int capture_level_order(BSTNode *root, char *buf, size_t bufsz) {
    int saved = dup(fileno(stdout));
    FILE *tmp = tmpfile();                 assert(tmp);
    int tfd = fileno(tmp);

    fflush(stdout);
    dup2(tfd, fileno(stdout));             // stdout → tmp

    // ---- 테스트 대상 호출 ----
    levelOrderTraversal(root);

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

// 공백/개행 무시, buf에서 정수 토큰을 순서대로 추출
static int parse_int_tokens(const char *buf, int *out, int cap) {
    int cnt = 0;
    const char *p = buf;
    while (*p) {
        while (*p==' '||*p=='\n'||*p=='\t'||*p=='\r'||*p==',') p++; // 콤마도 무시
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

// ---------- 테스트 케이스 ----------
static void TC_empty(void) {
    BSTNode *root = NULL;
    char buf[MAX_OUT];
    capture_level_order(root, buf, sizeof(buf));
    int expect[] = { /* nothing */ };
    expect_sequence_eq("TC_empty", buf, expect, 0);
}

static void TC_single(void) {
    BSTNode *root = NULL;
    insertBSTNode(&root, 42);
    char buf[MAX_OUT];
    capture_level_order(root, buf, sizeof(buf));
    int expect[] = {42};
    expect_sequence_eq("TC_single 42", buf, expect, 1);
    removeAll(&root);
}

static void TC_example_in_prompt(void) {
    // 예시: 20, 15, 50, 10, 18, 25, 80 → 레벨 오더: 20 15 50 10 18 25 80
    BSTNode *root = NULL;
    int vals[] = {20, 15, 50, 10, 18, 25, 80};
    for (int i=0;i<7;i++) insertBSTNode(&root, vals[i]);

    char buf[MAX_OUT];
    capture_level_order(root, buf, sizeof(buf));
    int expect[] = {20, 15, 50, 10, 18, 25, 80};
    expect_sequence_eq("TC_example_in_prompt", buf, expect, 7);
    removeAll(&root);
}

static void TC_left_heavy(void) {
    // 10, 8, 6, 4, 2 → 레벨 오더: 10 8 6 4 2
    BSTNode *root = NULL;
    int vals[] = {10, 8, 6, 4, 2};
    for (int i=0;i<5;i++) insertBSTNode(&root, vals[i]);

    char buf[MAX_OUT];
    capture_level_order(root, buf, sizeof(buf));
    int expect[] = {10, 8, 6, 4, 2};
    expect_sequence_eq("TC_left_heavy", buf, expect, 5);
    removeAll(&root);
}

static void TC_right_heavy(void) {
    // 5, 7, 9, 11 → 레벨 오더: 5 7 9 11
    BSTNode *root = NULL;
    int vals[] = {5, 7, 9, 11};
    for (int i=0;i<4;i++) insertBSTNode(&root, vals[i]);

    char buf[MAX_OUT];
    capture_level_order(root, buf, sizeof(buf));
    int expect[] = {5, 7, 9, 11};
    expect_sequence_eq("TC_right_heavy", buf, expect, 4);
    removeAll(&root);
}

static void TC_mixed(void) {
    // 삽입: 30, 20, 40, 10, 25, 35, 50, 5 → 레벨 오더: 30 20 40 10 25 35 50 5
    BSTNode *root = NULL;
    int vals[] = {30, 20, 40, 10, 25, 35, 50, 5};
    for (int i=0;i<8;i++) insertBSTNode(&root, vals[i]);

    char buf[MAX_OUT];
    capture_level_order(root, buf, sizeof(buf));
    int expect[] = {30, 20, 40, 10, 25, 35, 50, 5};
    expect_sequence_eq("TC_mixed", buf, expect, 8);
    removeAll(&root);
}

// ---------- main ----------
int main(void) {
    printf("🔹 [F1 levelOrderTraversal() 테스트 시작]\n");
    TC_empty();
    TC_single();
    TC_example_in_prompt();
    TC_left_heavy();
    TC_right_heavy();
    TC_mixed();
    printf("✅ 모든 테스트 통과\n");
    return 0;
}