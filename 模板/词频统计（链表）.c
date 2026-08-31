#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100

typedef struct Node
{
    char word[MAX_WORD_LEN];
    int count;
    struct Node *next;
} Node;

/* 插入单词或更新词频 */
void insertWord(Node **head, char *word)
{
    Node *pre = NULL;
    Node *cur = *head;

    /* 找到插入位置 */
    while (cur != NULL && strcmp(cur->word, word) < 0)
    {
        pre = cur;
        cur = cur->next;
    }

    /* 单词已存在 */
    if (cur != NULL && strcmp(cur->word, word) == 0)
    {
        cur->count++;
        return;
    }

    /* 创建新结点 */
    Node *newNode = (Node *)malloc(sizeof(Node));
    strcpy(newNode->word, word);
    newNode->count = 1;

    /* 插入链表 */
    if (pre == NULL)
    {
        newNode->next = *head;
        *head = newNode;
        *head = newNode;
    }
    else
    {
        newNode->next = cur;
        pre->next = newNode;
    }
}

int main()
{
    FILE *fp = fopen("article.txt", "r");
    if (fp == NULL)
    {
        return 0;
    }

    Node *head = NULL;
    char word[MAX_WORD_LEN];
    int len = 0;
    int ch;

    while ((ch = fgetc(fp)) != EOF)
    {
        if (isalpha(ch))
        {
            word[len++] = tolower(ch);
        }
        else
        {
            if (len > 0)
            {
                word[len] = '\0';
                insertWord(&head, word);
                len = 0;
            }
        }
    }

    /* 处理文件末尾单词 */
    if (len > 0)
    {
        word[len] = '\0';
        insertWord(&head, word);
    }

    fclose(fp);

    /* 输出结果 */
    Node *p = head;
    while (p != NULL)
    {
        printf("%s %d\n", p->word, p->count);
        p = p->next;
    }

    /* 释放链表 */
    while (head != NULL)
    {
        Node *temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}