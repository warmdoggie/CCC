#include <stdio.h>
#include <stdlib.h>
#define ElemType int
typedef struct LNode
{
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;
// 初始化循环单链表
bool InitList(LinkList &L)
{
    L = (LNode *)malloc(sizeof(LNode));
    if (L == NULL)
        return false;
    L->next = L;
    return true;
}
// 判空
bool Empty(LinkList L)
{
    if (L->next == L)
        return true;
    else
        return false;
}
// 判断结点p是否为循环单链表的表尾结点
bool IsTailNode(LinkList L, LNode *p)
{
    if (p == NULL)
        return false;
    if (p->next == L)
        return true;
    else
        return false;
}
