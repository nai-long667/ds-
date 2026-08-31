#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct BSTNode
{
    char word[105];
    int count;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

/* 插入单词到BST */
BSTNode *insert(BSTNode *root, char *word) //二叉查找树
{
    if (root == NULL)
    {
        BSTNode *p = (BSTNode *)malloc(sizeof(BSTNode));
        strcpy(p->word, word);
        p->count = 1;
        p->left = p->right = NULL;
        return p;
    }

    int cmp = strcmp(word, root->word);

    if (cmp == 0)
    {
        root->count++;
    }
    else if (cmp < 0)
    {
        root->left = insert(root->left, word);
    }
    else
    {
        root->right = insert(root->right, word);
    }

    return root;
}

/* 中序遍历输出词频统计结果 */
void inorder(BSTNode *root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    printf("%s %d\n", root->word, root->count);
    inorder(root->right);
}

int main()
{
    FILE *fp = fopen("article.txt", "r");
    if (fp == NULL)
        return 0;

    BSTNode *root = NULL;

    char word[105];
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
                root = insert(root, word);
                len = 0;
            }
        }
    }

    /* 处理文件末尾可能存在的单词 */
    if (len > 0)
    {
        word[len] = '\0';
        root = insert(root, word);
    }

    fclose(fp);

    /* 输出 root、root->right、root->right->right */
    if (root)
    {
        printf("%s", root->word);

        if (root->right)
        {
            printf(" %s", root->right->word);

            if (root->right->right)
            {
                printf(" %s", root->right->right->word);
            }
        }
        printf("\n");
    }

    /* 按字典序输出词频统计结果 */
    inorder(root);

    return 0;
}
