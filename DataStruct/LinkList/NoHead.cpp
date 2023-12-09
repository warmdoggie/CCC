#include <stdio.h>
#include <stdlib.h>
#define ElemType int
typedef struct LNode
{
    int data;
    struct LNode *next;
} LNode, *LinkList;
// 初始化
bool InitList(LinkList &L)
{
    L = NULL; // 开始表为空.因为没有头节点,所以L指向的就是第一个数据
    return true;
}
// 判断表为空
bool isEmpty(LinkList L)
{
    return (L == NULL);
}
// 按位序插入
bool LinkInsert(LinkList &L, int i, ElemType e)
{
    if (i < 1)
        return false;
    int j = 1;
    LNode *p = L;
    while (p != NULL && j < i - 1)
    {
        p = p->next;
        j++;
    }
    // InsertNextNode(p,e);
    if (p == NULL)
        return false;
    LNode *s;
    s = (LNode *)malloc(sizeof(LNode));
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}
// 指定结点p的后插操作
bool InsertNextNode(LNode *p, ElemType e)
{
    if (p == NULL)
        return false;
    LNode *s = (LNode *)malloc(sizeof(LNode));
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}
// 指定结点的前插操作
bool InsertPriorNode(LNode *p, int e)
{
    if (p == NULL)
        return false;
    LNode *s = (LNode *)malloc(sizeof(LNode));
    s->data = p->data;
    p->data = e;

    s->next = p->next;
    p->next = s;
    return true;
}
// 按位序删除
bool ListDelete(LinkList &L, int i, ElemType &e)
{
    if (i < 1)
        return false;
    LNode *p = L;
    int j;
    for (j = 1; j < i - 1; j++)
    {
        p = p->next;
    }
    if (p == NULL || p->next == NULL)
        return false;
    LNode *q = p->next;
    p->next = q->next;
    e = q->data;
    free(q);
    return true;
}
// 指定结点删除
bool DeleteNode(LNode *p)
{
    if (p == NULL)
        return false;
    LNode *q;
    q = p->next;
    p->data = q->data;
    p->next = q->next;
    free(q);
    return true;
}
// 按位序查找
LNode *GetElem(LinkList L, int i)
{
    if (i < 1)
        return NULL;
    int j;
    LNode *p = L;
    for (j = 1; j < i && p != NULL; j++)
    {
        p = p->next;
    }
    if (p == NULL)
        return NULL;
    else
        return p;
}
int main()
{
    LinkList L;
    InitList(L);
    isEmpty(L);
    InsertNextNode(L, 5);
    LinkInsert(L, 2, 3);
    int e;
    if (ListDelete(L, 2, e))
    {
        printf("%d", e);
    }
    else
        printf("input erro");
    return 0;
}