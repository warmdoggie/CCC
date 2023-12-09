#include <stdio.h>
#include <stdlib.h>
#define InitSize 10
typedef struct
{
    int *data;
    int MaxSize;
    int length; // 当前长度
} SqList;
// 初始化
void InitList(SqList &L)
{
    L.data = (int *)malloc(InitSize * sizeof(int));
    L.length = 0;
    L.MaxSize = InitSize;
}
// 增加顺序表长度
void IncreaseSize(SqList &L, int len)
{
    int *p;
    p = L.data;
    L.data = (int *)malloc((L.MaxSize + len) * sizeof(int));
    for (int i = 0; i < L.length; i++)
        L.data[i] = p[i];
    L.MaxSize += len;
    free(p);
}

SqList TranS(SqList &L)
{
    int i, temp;
    for (i = 0; i < L.length / 2; i++)
    {
        temp = L.data[i];
        L.data[i] = L.data[L.length - 1 - i];
        L.data[L.length - 1 - i] = temp;
    }
    return L;
}
int main()
{
    SqList L;
    InitList(L);
    printf("INput the length:\n");
    scanf("%d", &L.length);
    if (InitSize < L.length + 1)
    {
        int add = L.length + 1 - InitSize;
        IncreaseSize(L, add);
    }
    printf("INput the List please:\n");
    for (int i = 0; i < L.length; i++)
    {
        scanf("%d", &L.data[i]);
    }
    SqList N = TranS(L);
    printf("Print the reversed List:\n");
    for (int i = 0; i < N.length; i++)
    {
        printf("%d ", N.data[i]);
    }
    free(L.data);
    return 0;
}
