#define InitSize 10
#include <stdio.h>
#include <stdlib.h>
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
// 插入
bool ListInsert(SqList &L, int i, int e)
{
    if (i < 1 || i > L.length + 1)
        return false;
    int j;
    for (j = L.length; j >= i; j--)
        L.data[j] = L.data[j - 1];
    L.data[i - 1] = e;
    L.length++;
    return true;
}
// 删除
bool ListDelete(SqList &L, int i, int &e)
{
    // 引用e是因为将删除的值赋给e(在主函数已经定义)后,主函数要求输出被删除的值
    // 所以通过e来传出被删除的值,应用&e,即可在原地址上修改e
    if (i < 1 || i > L.length + 1)
        return false;
    e = L.data[i - 1];
    for (int j = i; j < L.length; j++)
        L.data[j - 1] = L.data[j];
    L.length--;
    return true;
}
// 按位序查找 返回值
int GetElem(SqList L, int i)
{
    if (i < 1 || i > L.length)
        return false;
    else
        return L.data[i - 1];
}
// 按值查找 返回位序 数组下标+1
int LocateElem(SqList L, int e)
{
    for (int i = 0; i < L.length; i++)
        if (L.data[i] == e)
            return i + 1;
    return 0;
}
int main()
{
    SqList L;
    InitList(L);
    // code
    IncreaseSize(L, 5);
    int e = -1;
    if (ListDelete(L, 5, e))
        printf("被删除的值是:%e\n", e);
    else
        printf("删除失败\n");
    return 0;
}
