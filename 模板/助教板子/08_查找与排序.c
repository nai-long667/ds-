/*
 * 查找与排序（第七次作业）
 *
 * 【功能清单】
 *   Part A 查找（有序单词表 / 索引表 / 散列表）
 *     searchSeqSorted · searchBin · searchBuildLetterIndex · searchByIndex
 *     hashStr · HashNode · hashInsertTail · searchHashChain · hashFreeAll
 *   Part B 排序（与 OJ sort.c 算法一致，返回比较次数）
 *     sortSwap · sortSelect · sortBubble · sortInsert · sortBinInsert
 *     sortHeapAdjust · sortHeap · sortMerge · sortMergeSort · sortQuick
 *   Part C 辅助工具
 *     timeOverlap · searchLinearInt
 *
 * 用法：把需要的宏、结构体和函数复制到你的 .c 文件里。
 * 约定：查找函数返回 1 表示找到、0 表示未找到；排序函数返回元素比较次数。
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ==================== 宏与常量 ==================== */

#define WORD_MAX   21      /* 单词最大长度（含 '\0'） */
#define DICT_MAX   3500    /* 字典最大单词数 */
#define NHASH      3001    /* 散列表长度（与作业一致） */
#define HASH_MULT  37      /* 散列乘数（与作业一致） */

/* ==================== Part A：查找 ==================== */

/*
 * 功能：在已按字典序排好序的单词表中做顺序查找
 *       遇到相同或第一个比 key 大的单词即停止
 * 返回：1 找到，0 未找到；*cmpCount 为 strcmp 比较次数
 *
 * 使用示例：
 *   int cnt;
 *   if (searchSeqSorted(words, n, "yes", &cnt))
 *       printf("1 %d\n", cnt);
 */
int searchSeqSorted(const char words[][WORD_MAX], int n,
                    const char *key, int *cmpCount)
{
    int i, cond;

    *cmpCount = 0;
    for (i = 0; i < n; i++) {
        cond = strcmp(words[i], key);
        (*cmpCount)++;
        if (cond == 0)
            return 1;
        if (cond > 0)
            return 0;
    }
    return 0;
}

/*
 * 功能：折半查找（上课 PPT 标准写法）
 * 返回：1 找到，0 未找到；*cmpCount 为比较次数
 *
 * 使用示例：
 *   int cnt;
 *   searchBin(words, n, "wins", &cnt);   // 未找到，cnt 约为 log2(n)
 */
int searchBin(const char words[][WORD_MAX], int n,
              const char *key, int *cmpCount)
{
    int low, high, mid, res;

    low = 0;
    high = n - 1;
    *cmpCount = 0;
    while (low <= high) {
        mid = (low + high) / 2;
        (*cmpCount)++;
        res = strcmp(words[mid], key);
        if (res == 0)
            return 1;
        if (res < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return 0;
}

/*
 * 功能：为已排序单词表构建 26 字母索引表
 *       index[c-'a'][0] = 以 c 为首字母的单词起始下标
 *       index[c-'a'][1] = 该字母对应单词个数
 * 返回：无
 *
 * 使用示例：
 *   int index[26][2];
 *   searchBuildLetterIndex(words, n, index);
 */
void searchBuildLetterIndex(const char words[][WORD_MAX], int n,
                            int index[26][2])
{
    int i, k;
    char first;

    for (k = 0; k < 26; k++)
        index[k][0] = index[k][1] = 0;

    if (n == 0)
        return;

    first = 'a';
    index[first - 'a'][0] = 0;
    for (i = 0; i < n; i++) {
        if (words[i][0] > first) {
            index[first - 'a'][1] = i - index[first - 'a'][0];
            index[words[i][0] - 'a'][0] = i;
            first = words[i][0];
        }
    }
    index[first - 'a'][1] = n - index[first - 'a'][0];
}

/*
 * 功能：在指定下标范围内对折半查找（供索引查找内部使用）
 * 返回：1 找到，0 未找到；*cmpCount 为比较次数
 */
int searchBinRange(const char words[][WORD_MAX], int low, int high,
                   const char *key, int *cmpCount)
{
    int mid, res;

    *cmpCount = 0;
    while (low <= high) {
        mid = (low + high) / 2;
        (*cmpCount)++;
        res = strcmp(words[mid], key);
        if (res == 0)
            return 1;
        if (res < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return 0;
}

/*
 * 功能：索引表 + 折半查找
 * 返回：1 找到，0 未找到；*cmpCount 为比较次数
 *
 * 使用示例：
 *   int cnt;
 *   searchByIndex(words, index, "yes", &cnt);
 */
int searchByIndex(const char words[][WORD_MAX], int index[26][2],
                  const char *key, int *cmpCount)
{
    int low, high;

    low = index[key[0] - 'a'][0];
    high = index[key[0] - 'a'][0] + index[key[0] - 'a'][1] - 1;
    return searchBinRange(words, low, high, key, cmpCount);
}

/*
 * 功能：计算字符串散列值（作业给定公式）
 * 返回：0 .. NHASH-1
 */
unsigned int hashStr(const char *str)
{
    unsigned int h = 0;
    const char *p;

    for (p = str; *p != '\0'; p++)
        h = HASH_MULT * h + (unsigned char)*p;
    return h % NHASH;
}

typedef struct HashNode {
    char word[WORD_MAX];
    struct HashNode *link;
} HashNode;

/*
 * 功能：向散列表指定桶的链表尾插入单词
 *       字典按序读入时，链自然保持字典序（与 find.c 参考实现一致）
 * 返回：无
 */
void hashInsertTail(HashNode *table[], const char *word)
{
    HashNode *p, *q;
    unsigned int k;

    k = hashStr(word);
    p = (HashNode *)malloc(sizeof(HashNode));
    strcpy(p->word, word);
    p->link = NULL;
    if (table[k] == NULL)
        table[k] = p;
    else {
        q = table[k];
        while (q->link != NULL)
            q = q->link;
        q->link = p;
    }
}

/*
 * 功能：链地址法散列查找
 *       在冲突链表中顺序比较，遇到更大单词或链表结束即停止
 * 返回：1 找到，0 未找到；*cmpCount 为比较次数
 */
int searchHashChain(HashNode *table[], const char *key, int *cmpCount)
{
    HashNode *p;
    int cond;

    *cmpCount = 0;
    p = table[hashStr(key)];
    while (p != NULL) {
        cond = strcmp(p->word, key);
        (*cmpCount)++;
        if (cond == 0)
            return 1;
        if (cond > 0)
            return 0;
        p = p->link;
    }
    return 0;
}

/*
 * 功能：释放散列表全部结点
 * 返回：无
 */
void hashFreeAll(HashNode *table[])
{
    int i;
    HashNode *p, *q;

    for (i = 0; i < NHASH; i++) {
        p = table[i];
        while (p != NULL) {
            q = p->link;
            free(p);
            p = q;
        }
        table[i] = NULL;
    }
}

/* ==================== Part B：排序 ==================== */

/*
 * 功能：交换两个整数
 * 返回：无
 */
void sortSwap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

/*
 * 功能：简单选择排序（升序）
 *       比较次数 = 选择最小元素时的两两比较次数
 * 返回：比较次数
 *
 * 使用示例：
 *   int cmp = sortSelect(a, n);
 *   printf("%d\n", cmp);
 */
int sortSelect(int k[], int n)
{
    int i, j, d, temp, t = 0;

    for (i = 0; i < n - 1; i++) {
        d = i;
        for (j = i + 1; j < n; j++) {
            if (k[j] < k[d])
                d = j;
            t++;
        }
        if (d != i) {
            temp = k[d];
            k[d] = k[i];
            k[i] = temp;
        }
    }
    return t;
}

/*
 * 功能：冒泡排序（升序，与 sort.c 一致）
 *       从后向前扫描；某趟无交换则提前结束
 *       比较次数 = 相邻元素比较次数
 * 返回：比较次数
 */
int sortBubble(int k[], int n)
{
    int i, j, flag = 1, temp, t = 0;

    for (i = n - 1; i > 0 && flag == 1; i--) {
        flag = 0;
        for (j = 0; j < i; j++) {
            if (k[j] > k[j + 1]) {
                temp = k[j];
                k[j] = k[j + 1];
                k[j + 1] = temp;
                flag = 1;
            }
            t++;
        }
    }
    return t;
}

/*
 * 功能：直接插入排序（升序）
 * 返回：比较次数
 */
int sortInsert(int k[], int n)
{
    int i, j, temp, t = 0;

    for (i = 1; i < n; i++) {
        temp = k[i];
        j = i - 1;
        while (j >= 0) {
            t++;
            if (k[j] <= temp)
                break;
            k[j + 1] = k[j];
            j--;
        }
        k[j + 1] = temp;
    }
    return t;
}

/*
 * 功能：折半插入排序（升序）
 *       用折半查找确定插入位置，再移动元素
 * 返回：比较次数（仅统计折半过程中的元素比较）
 */
int sortBinInsert(int k[], int n)
{
    int i, low, high, mid, temp, t = 0;

    for (i = 1; i < n; i++) {
        temp = k[i];
        low = 0;
        high = i - 1;
        while (low <= high) {
            mid = (low + high) / 2;
            t++;
            if (k[mid] <= temp)
                low = mid + 1;
            else
                high = mid - 1;
        }
        for (mid = i - 1; mid >= low; mid--)
            k[mid + 1] = k[mid];
        k[low] = temp;
    }
    return t;
}

/*
 * 功能：堆调整（大顶堆下沉，与 sort.c 红字语句一致）
 *       比较次数 = 根与孩子的比较次数（while 内 t++）
 * 返回：本次调整中的比较次数
 */
int sortHeapAdjust(int k[], int i, int n)
{
    int j, temp, t = 0;

    temp = k[i];
    j = 2 * i + 1;
    while (j < n) {
        t++;
        if (j < n - 1 && k[j] < k[j + 1])
            j++;
        if (temp >= k[j])
            break;
        k[(j - 1) / 2] = k[j];
        j = 2 * j + 1;
    }
    k[(j - 1) / 2] = temp;
    return t;
}

/*
 * 功能：堆排序（升序，先建大顶堆再依次取出堆顶）
 * 返回：总比较次数
 */
int sortHeap(int k[], int n)
{
    int i, temp, t = 0;

    for (i = n / 2 - 1; i >= 0; i--)
        t += sortHeapAdjust(k, i, n);
    for (i = n - 2; i >= 0; i--) {
        temp = k[i + 1];
        k[i + 1] = k[0];
        k[0] = temp;
        t += sortHeapAdjust(k, 0, i + 1);
    }
    return t;
}

/*
 * 功能：归并两段有序区间 [left..leftend] 与 [leftend+1..rightend]
 *       比较次数 = merge 中红字 if 的执行次数
 * 返回：本次归并的比较次数
 */
int sortMerge(int x[], int tmp[], int left, int leftend, int rightend)
{
    int i = left, j = leftend + 1, q = left, t = 0;

    while (i <= leftend && j <= rightend) {
        t++;
        if (x[i] <= x[j])
            tmp[q++] = x[i++];
        else
            tmp[q++] = x[j++];
    }
    while (i <= leftend)
        tmp[q++] = x[i++];
    while (j <= rightend)
        tmp[q++] = x[j++];
    for (i = left; i <= rightend; i++)
        x[i] = tmp[i];
    return t;
}

/*
 * 功能：归并排序递归体
 * 返回：比较次数
 */
int sortMergeRec(int k[], int tmp[], int left, int right)
{
    int center, t = 0;

    if (left < right) {
        center = (left + right) / 2;
        t += sortMergeRec(k, tmp, left, center);
        t += sortMergeRec(k, tmp, center + 1, right);
        t += sortMerge(k, tmp, left, center, right);
    }
    return t;
}

/*
 * 功能：二路归并排序（升序，递归版）
 * 返回：总比较次数；tmp 需由调用方提供长度 n 的临时数组
 */
int sortMergeSort(int k[], int tmp[], int n)
{
    if (n <= 0)
        return 0;
    return sortMergeRec(k, tmp, 0, n - 1);
}

/*
 * 功能：快速排序（升序，与 sort.c 一致：选 left 为基准）
 *       比较次数 = 分界元素与其它元素的比较次数
 * 返回：总比较次数
 */
int sortQuick(int k[], int left, int right)
{
    int i, last, t = 0;

    if (left < right) {
        last = left;
        for (i = left + 1; i <= right; i++) {
            if (k[i] < k[left])
                sortSwap(&k[++last], &k[i]);
            t++;
        }
        sortSwap(&k[left], &k[last]);
        t += sortQuick(k, left, last - 1);
        t += sortQuick(k, last + 1, right);
    }
    return t;
}

/* ==================== Part C：辅助工具 ==================== */

/*
 * 功能：判断两段 6 位时间串 [in1,out1] 与 [in2,out2] 是否重叠
 *       端点重合也算重叠（same.c 规则）
 * 返回：1 重叠，0 不重叠
 *
 * 使用示例：
 *   if (timeOverlap("060615", "080239", "063601", "063802"))
 *       printf("overlap\n");
 */
int timeOverlap(const char *in1, const char *out1,
                const char *in2, const char *out2)
{
    if (strcmp(in1, in2) >= 0 && strcmp(in1, out2) <= 0)
        return 1;
    if (strcmp(in2, in1) >= 0 && strcmp(in2, out1) <= 0)
        return 1;
    return 0;
}

/*
 * 功能：在整型数组中线性查找 key
 * 返回：找到的下标；未找到返回 -1
 *
 * 使用示例（time.c 合并同学记录时可改写为结构体版）：
 *   int pos = searchLinearInt(ids, m, newId);
 */
int searchLinearInt(const int arr[], int n, int key)
{
    int i;

    for (i = 0; i < n; i++)
        if (arr[i] == key)
            return i;
    return -1;
}
