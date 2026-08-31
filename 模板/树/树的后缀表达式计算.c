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


char a[50];
char b[50][10];
typedef struct EtNode {
	int isOp;
	int value;
	char op;
	struct EtNode *left;
	struct EtNode *right;
} EtNode;

EtNode *etNewNum(int v)
{
	EtNode *p = (EtNode *)malloc(sizeof(EtNode));
	p->isOp = 0;
	p->value = v;
	p->op = '\0';
	p->left = NULL;
	p->right = NULL;
	return p;
}

EtNode *etNewOp(char op, EtNode *l, EtNode *r)
{
	EtNode *p = (EtNode *)malloc(sizeof(EtNode));
	p->isOp = 1;
	p->op = op;
	p->value = 0;
	p->left = l;
	p->right = r;
	return p;
}

struct EtNode  *zhan[100];
int top=-1;
void jin (struct EtNode  *zhan[],struct EtNode *p)
{
	zhan[++top]=p;
}
struct EtNode* chu(struct EtNode  *zhan[])
{
	return zhan[top--];
}

int etEval(EtNode *root)
{
	int a, b;
	
	if (root->isOp == 0)
		return root->value;
	a = etEval(root->left);
	b = etEval(root->right);
	if (root->op == '+')
		return a + b;
	if (root->op == '-')
		return a - b;
	if (root->op == '*')
		return a * b;
	if (root->op == '/')
		return a / b;
	return 0;
}
int btHeight(const EtNode *root)
{
	int hl, hr;
	
	if (root == NULL)
		return 0;
	hl = btHeight(root->left);
	hr = btHeight(root->right);
	if (hl > hr)
		return hl + 1;
	return hr + 1;
}

int main()
{
	int i=0;
	char c;
	while((c=getchar())&&c!='=')
	{
		if(c!=' ')
		{
			a[i]=c;
			i++;
		}
	}
	a[i]='\0';
	int len = infixToPostfix(a, b);
	for(int k=0;k<len;k++)
	{
		
		
		if(isdigit(b[k][0]))
		{
			
			jin(zhan,etNewNum(atoi(b[k])));
		}
		else
		{
			EtNode *ri=chu(zhan);
			EtNode *le=chu(zhan);
			jin(zhan,etNewOp(b[k][0],le,ri));
		}
		
	}
	//建树完成
	EtNode *root=chu(zhan);
	printf("%d\n",btHeight(root));
	printf("%d\n",etEval(root));
	
}