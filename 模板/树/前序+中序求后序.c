/* ==================== 解题部分 ==================== */

/*
 * 功能：在中序序列中查找目标值的位置
 * 参数：inorder - 中序序列数组
 *       start  - 查找起始位置
 *       end    - 查找结束位置
 *       target - 要查找的目标值
 * 返回：目标值在数组中的索引，如果没找到返回 -1
 */
int findInInorder(int *inorder, int start, int end, int target)
{
    for (int i = start; i <= end; i++)
    {
        if (inorder[i] == target)
        {
            return i;
        }
    }
    return -1;
}

/*
 * 功能：根据前序和中序遍历序列重建二叉树
 * 参数：preorder - 前序遍历序列数组
 *       inorder  - 中序遍历序列数组
 *       preStart - 前序序列起始索引
 *       preEnd   - 前序序列结束索引
 *       inStart  - 中序序列起始索引
 *       inEnd    - 中序序列结束索引
 * 返回：重建的二叉树根节点指针
 */
BinNode *rebuildTree(int *preorder, int *inorder,
                     int preStart, int preEnd,
                     int inStart, int inEnd)
{
    // 递归终止条件：序列为空
    if (preStart > preEnd || inStart > inEnd)
    {
        return NULL;
    }

    // 前序遍历的第一个节点是根节点
    int rootData = preorder[preStart];
    BinNode *root = btNewNode(rootData);
    if (root == NULL)
    {
        return NULL;
    }

    // 在中序遍历中找到根节点的位置
    int rootIndex = findInInorder(inorder, inStart, inEnd, rootData);

    // 计算左子树的节点个数
    int leftSize = rootIndex - inStart;

    // 递归构建左子树
    root->left = rebuildTree(preorder, inorder,
                             preStart + 1, preStart + leftSize,
                             inStart, rootIndex - 1);

    // 递归构建右子树
    root->right = rebuildTree(preorder, inorder,
                              preStart + leftSize + 1, preEnd,
                              rootIndex + 1, inEnd);

    return root;
}

/*
 * 功能：后序遍历并将结果存储到数组中（不带空格）
 * 参数：root   - 二叉树根节点
 *       result - 存储结果的数组
 *       index  - 当前存储位置的指针
 */
void postorderToArray(BinNode *root, int *result, int *index)
{
    if (root == NULL)
    {
        return;
    }

    postorderToArray(root->left, result, index);
    postorderToArray(root->right, result, index);
    result[(*index)++] = root->data;
}

int main()
{
    int n;
    scanf("%d", &n);

    int preorder[20];
    int inorder[20];

    // 读取前序遍历序列
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &preorder[i]);
    }

    // 读取中序遍历序列
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &inorder[i]);
    }

    // 重建二叉树
    BinNode *root = rebuildTree(preorder, inorder, 0, n - 1, 0, n - 1);

    // 后序遍历并将结果存入数组
    int result[20];
    int index = 0;
    postorderToArray(root, result, &index);

    // 输出结果，格式要求：数字之间以一个空格分隔，行末无多余空格
    for (int i = 0; i < n; i++)
    {
        printf("%d", result[i]);
        if (i < n - 1)
        {
            printf(" ");
        }
    }
    printf("\n");

    // 释放二叉树内存
    btDestroy(root);

    return 0;
}