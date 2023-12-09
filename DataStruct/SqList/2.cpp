#include <stdio.h>
#include <stdlib.h>
#define MaxSize 100
typedef struct
{
    int data[MaxSize];
    int length;
} SqList;
int min(int len1, int len2)
{
    if (len1 <= len2)
        return len1;
    else
        return len2;
}
// 初始化顺序表
void InitList(SqList &L)
{
    L.length = 0;
}
// 插入
bool ListInsert(SqList &L, int i, int e)
{
    if (i < 1 || i > L.length + 1 || L.length > MaxSize)
        return false;
    for (int j = L.length; j >= i; j--)
        L.data[j] = L.data[j - 1];
    L.data[i - 1] = e;
    L.length++;
    return true;
}
int ListCompare(SqList L1, SqList L2)
{
    int i, count = 0;
    int minLen = min(L1.length, L2.length);
    for (i = 0; i < minLen; i++)
    {
        if (L1.data[i] == L2.data[i])
            count++;
        else
            break;
    }
    if (count == minLen)
    {
        if (L1.length == L2.length)
            return 0;
        else if (L1.length < L2.length)
            return -1;
        else
            return 1;
    }
    else
    {
        if (count < minLen)
        {
            if (L1.data[count] < L2.data[count])
                return -1;
            else
                return 1;
        }
        else
        {
            return 0;
        }
    }
    return 0;
}
int main()
{
    SqList L1, L2;
    InitList(L1);
    InitList(L2);
    int num1 = 0, num2 = 0, n = 0, m = 0;
    int i, j;
    printf("请输入线性表1和2的长度：\n");
    scanf("%d %d", &n, &m);
    L1.length = n;
    L2.length = m;
    printf("请输入线性表1的数据（输入-1结束）：\n");
    for (i = 0; i < L1.length; i++)
    {
        scanf("%d", &num1);
        if (!ListInsert(L1, i + 1, num1))
            exit(0);
        if (num1 == -1)
            break;
    }
    printf("请输入线性表2的数据（输入-1结束）：\n");
    for (j = 0; j < L2.length; j++)
    {

        scanf("%d", &num2);
        if (!ListInsert(L2, j + 1, num2))
            exit(0);
        if (num2 == -1)
            break;
    }
    int p = ListCompare(L1, L2);
    printf("%d", p);
    return 0;
}