#include <stdio.h>
#include <stdlib.h>
#define ElemType int
typedef struct DNode
{
    ElemType data;
    struct DNode *prior, *next;
} *LinkList, DNode;
// 初始化双链表

bool InitList(LinkList &L)
{
    L = (DNode *)malloc(sizeof(DNode));
    if (L == NULL)
        return false;
    L->next = NULL;
    L->prior = NULL;
    return true;
}
// 判断双链表是否为空
bool Empty(LinkList L)
{
    if (L->next == NULL) // 判断头结点的next指针是否为空
        return true;
    else
        return false;
}

// 后插结点
bool InsertNextDNode(DNode *p, DNode *s)
{
    if (s == NULL || p == NULL)
        return false;

    s->prior = p;
    s->next = p->next;
    if (p->next != NULL)
        p->next->prior = s;
    p->next = s;
    return true;
}
// 按位序插入== 从头节点开始找到某位序的前驱结点
// 对其进行后插操作

bool LinkInsert(LinkList &L, int i, ElemType e)
{
    DNode *s = L;
    int j = 0;
    while (j < i - 1 && s->next != NULL)
    {
        s = s->next;
        j++;
    }
    DNode *q = (DNode *)malloc(sizeof(DNode));
    q->data = e;
    if (InsertNextDNode(s, q))
    {
        return true;
    }
}
// 删除p结点的后继结点
bool DelNextDNode(DNode *p)
{
    if (p == NULL)
        return false;
    DNode *s = p->next;
    if (s == NULL)
        return false;
    p->next = s->next;
    if (s->next != NULL)
        s->next->prior = p;
    free(s);
    return true;
}
// 销毁一个双链表
bool DestoryList(LinkList &L)
{
    while (L->next != NULL)
    {
        DelNextDNode(L);
    }
    free(L);
    L = NULL;
    return true;
}
int main()
{
    LinkList L;
    InitList(L);
}