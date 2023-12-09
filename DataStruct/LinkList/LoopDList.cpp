// 循环双链表
#include <stdio.h>
#include <stdlib.h>
#define ElemType int
typedef struct DNode
{
    ElemType data;
    struct DNode *prior, *next;
} DNode, *DLinkList;
bool InitList(DLinkList &L)
{
    L = (DNode *)malloc(sizeof(DNode));
    if (L == NULL)
        return false;

    L->next = L;
    L->prior = L;
    return true;
}
void testDLinkList()
{
    // 初始化循环单链表
    DLinkList L;
    InitList(L);
    //...
}
bool Empty(DLinkList L)
{
    if (L->next == L)
        return true;
    else
        return false;
}
bool isTail(DLinkList L, DNode *p)
{
    if (p->next == L)
        return true;
    else
        return false;
}
// 双链表的插入
bool InsertNextDNode(DNode *p, DNode *s)
{
    if (p == NULL || s == NULL)
        return false;
    s->next = p->next;
    p->next->prior = s;
    p->next = s;
    s->prior = p;
    return true;
}
// 双链表的删除
bool DelList(DLinkList &L)
{
    if (L == NULL)
        return false;
    DNode *p;
    while (L->next != L)
    { // 删除L头节点的后继结点
        p = L->next;
        L->next = p->next;
        p->next->prior = L;
        free(p);
    }
}