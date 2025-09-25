#define _CRT_SECURE_NO_WARNINGS //Visual Studio용 "보안 경고문 무시 코드" 그 이외에는 이 줄을 반드시 지울 것


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

// 연산자 우선순위
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// 연산 수행
long double applyOp(long double a, long double b, char op) {
    if (op == '/' && b == 0) {
        printf("오류: 0으로 나눌 수 없습니다!\n");
        return 0;
    }
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/': return a / b;
    }
    return 0;
}

// 후위 표기식 계산
long double evaluatePostfix(char tokens[][MAX], int count) {
    long double stack[MAX];
    int top = -1;

    for (int i = 0; i < count; i++) {
        if (isdigit(tokens[i][0]) || (tokens[i][0] == '-' && isdigit(tokens[i][1]))) {
            stack[++top] = atof(tokens[i]);
        }
        else {
            long double val2 = stack[top--];
            long double val1 = stack[top--];
            stack[++top] = applyOp(val1, val2, tokens[i][0]);
        }
    }
    return stack[top];
}

// 중위에서 후위로 바꿈
int infixToPostfix(const char* expr, char output[][MAX], char* piInfo) {
    char opStack[MAX];
    int top = -1, outIndex = 0, i = 0;
    piInfo[0] = '\0';

    while (expr[i]) {
        if (isspace(expr[i])) {
            i++;
            continue;
        }

        // 원주율을 문자열로 처리함
        if (expr[i + 1] == 'p') {
            if (expr[i] == '*') strcat(piInfo, "π");
            else if (expr[i] == '+') strcat(piInfo, "+π");
            else if (expr[i] == '-') strcat(piInfo, "-π");
            else if (expr[i] == '/') strcat(piInfo, "/π");
            i += 2;
            continue;
        }

        // 숫자를 처리함
        if (isdigit(expr[i]) || (expr[i] == '-' && isdigit(expr[i + 1]))) {
            char num[MAX] = { 0 };
            int j = 0;
            if (expr[i] == '-') num[j++] = expr[i++];
            while (isdigit(expr[i]) || expr[i] == '.' || expr[i] == 'e' || expr[i] == 'E' ||
                (expr[i] == '+' || expr[i] == '-') && (expr[i - 1] == 'e' || expr[i - 1] == 'E')) {
                num[j++] = expr[i++];
            }
            strcpy(output[outIndex++], num);
            continue;
        }

        // 연산자를 처리함
        if (strchr("+-*/", expr[i])) {

            while (top != -1 && precedence(opStack[top]) >= precedence(expr[i])) {
                char op[2] = { opStack[top--], '\0' };
                strcpy(output[outIndex++], op);
            }
            opStack[++top] = expr[i++];
        }
        else {
            i++;
        }
    }

    while (top != -1) {
        char op[2] = { opStack[top--], '\0' };
        strcpy(output[outIndex++], op);
    }

    return outIndex;
}



int main() {
    char input[200];
    long double currentResult = 0.0;
    int firstInput = 1;
    char piString[200] = "";

    printf("=== 계산기 ===\n");
    printf("파이 입력: p / 초기화: r / 종료: q\n\n");

    while (1) {
        printf("입력: ");
        fgets(input, sizeof(input), stdin);

        // 개행 문자 제거
        input[strcspn(input, "\n")] = '\0';

        if (input[0] == 'q') break;
        if (input[0] == 'r') {
            currentResult = 0.0;
            firstInput = 1;
            piString[0] = '\0';
            printf("계산 결과 초기화.\n\n");
            continue;
        }

        char expr[512];

        if (firstInput) {
            strcpy(expr, input);
            firstInput = 0;
        }
        else {
            if (strchr("+-*/", input[0])) { // 연산자 + 숫자 형태일 경우
                snprintf(expr, sizeof(expr), "%.20Lg%c%s", currentResult, input[0], input + 1);
                printf("DEBUG - 계산식: %s\n", expr);
            }
            else {
                strcpy(expr, input);
            }
        }

        char postfix[MAX][MAX];
        char piOutput[100];
        int tokenCount = infixToPostfix(expr, postfix, piOutput);

        if (strlen(piOutput) > 0) {
            strcat(piString, piOutput);
        }

        long double result = evaluatePostfix(postfix, tokenCount);
        currentResult = result;

        printf("결과: %.3Lf%s\n\n", result, piString);
    }

    printf("계산 종료\n");
    return 0;
}
