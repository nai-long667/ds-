#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 1000

// 栈结构
typedef struct {
    char data[MAX][10];  // 存储运算符或括号
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

void push(Stack *s, char *str) {
    if (s->top < MAX - 1) {
        s->top++;
        strcpy(s->data[s->top], str);
    }
}

char* pop(Stack *s) {
    if (s->top >= 0) {
        return s->data[s->top--];
    }
    return NULL;
}

char* peek(Stack *s) {
    if (s->top >= 0) {
        return s->data[s->top];
    }
    return NULL;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

// 获取运算符优先级
int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// 判断是否为运算符
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// 中缀表达式转后缀表达式
// 输入: 中缀表达式字符串（无空格）
// 输出: 后缀表达式字符串数组，返回长度
int infixToPostfix(char *infix, char postfix[][10]) {
    Stack s;
    initStack(&s);
    
    int i = 0;      // 遍历中缀表达式的下标
    int idx = 0;    // 后缀表达式数组下标
    
    while (infix[i] != '\0') {
        // 1. 遇到数字：直接输出到后缀表达式
        if (isdigit(infix[i])) {
            int j = 0;
            while (isdigit(infix[i])) {
                postfix[idx][j++] = infix[i++];
            }
            postfix[idx][j] = '\0';
            idx++;
            continue;  // 继续循环（i已经指向下一个字符）
        }
        
        // 2. 遇到左括号：压栈
        else if (infix[i] == '(') {
            push(&s, "(");
        }
        
        // 3. 遇到右括号：弹出运算符直到左括号
        else if (infix[i] == ')') {
            char *topOp = pop(&s);
            while (topOp != NULL && topOp[0] != '(') {
                strcpy(postfix[idx++], topOp);
                topOp = pop(&s);
            }
        }
        
        // 4. 遇到运算符
        else if (isOperator(infix[i])) {
            char curOp[2] = {infix[i], '\0'};
            
            // 弹出优先级 >= 当前运算符的栈顶运算符
            while (!isEmpty(&s)) {
                char *topOp = peek(&s);
                if (topOp[0] == '(') break;
                if (priority(topOp[0]) >= priority(curOp[0])) {
                    strcpy(postfix[idx++], pop(&s));
                } else {
                    break;
                }
            }
            push(&s, curOp);
        }
        
        i++;
    }
    
    // 5. 将栈中剩余运算符全部弹出
    while (!isEmpty(&s)) {
        strcpy(postfix[idx++], pop(&s));
    }
    
    return idx;  // 返回后缀表达式长度
}















// 输出后缀表达式（用于测试）
void printPostfix(char postfix[][10], int len) {
    for (int i = 0; i < len; i++) {
        printf("%s ", postfix[i]);
    }
    printf("\n");
}




// 示例
int main() {
    // 输入中缀表达式（去掉空格）
    char infix[] = "24/(1+2+36/6/2-2)*(12/2/2)";
    
    char postfix[MAX][10];
    int len = infixToPostfix(infix, postfix);
    
    printf("后缀表达式：\n");
    printPostfix(postfix, len);
    
    return 0;
}