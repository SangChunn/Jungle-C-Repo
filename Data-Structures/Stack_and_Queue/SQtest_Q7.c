#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "Q7_C_SQ.c"

/************** Helpers **************/
static void run_case(const char *expr, int expect_not_balanced) {
    char buf[512];
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "%s", expr ? expr : "");

    int got = balanced(buf);
    // 즉, balanced()는 "불균형이면 1, 균형이면 0"을 반환해야 함
    if (got != expect_not_balanced) {
        printf("❌ FAIL: input=\"%s\" got=%d expect=%d\n",
               expr, got, expect_not_balanced);
    }
    assert(got == expect_not_balanced);
    printf("✅ PASS: \"%s\" -> %s\n", expr, got ? "not balanced" : "balanced");
}

/************** Tests **************/
static void test_balanced(void) {
    printf("🔹 [Q7 balanced(char*) 테스트 시작]\n");

    // ✅ 균형 (expect_not_balanced = 0)
    run_case("", 0);                 
    run_case("()", 0);
    run_case("[]", 0);
    run_case("{}", 0);
    run_case("([])", 0);
    run_case("{[]()[]}", 0);
    run_case("(((())))", 0);
    run_case("[][]{}()", 0);
    run_case("{{{{}}}}", 0);
    run_case("{{}}", 0);

    // ❌ 불균형 (expect_not_balanced = 1)
    run_case("(", 1);                
    run_case(")", 1);               
    run_case("][", 1);               
    run_case("}{", 1);
    run_case("(]", 1);              
    run_case("[)", 1);
    run_case("([)]", 1);             
    run_case("{{)]", 1);             
    run_case("[({{)])", 1);         
}

/************** main **************/
int main(void) {
    test_balanced();
    printf("✅ Q7 balanced 테스트 통과\n");
    return 0;
}