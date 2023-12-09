#include <stdio.h>
#include <stdlib.h>
#define ElemType int
typedef struct LNode
{
    int data;
    struct LNode *next;
} LNode, *LinkList;
// 带头节点初始化 先创建一个空间放头节点
bool InitList(LinkList &L)
{
    L = (LNode *)malloc(sizeof(LNode)); // 一个LNode型给到L!
    if (L == NULL)
        return false;
    else
    {
        L->next = NULL;
        return true;
    }
}
// 判空
bool isEmpty(LinkList L)
{
    return (L->next == NULL);
}
// 按位序插入
bool LinkInsert(LinkList &L, int i, ElemType e)
{
    if (i < 1 || L == NULL)
        return false;

    LNode *p = L; // 指向当前的节点

    for (int j = 0; p != NULL && j < i - 1; j++)
    {
        p = p->next;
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
    LNode *p = L; //*p = GetElem(L,i-1);
    int j;
    for (j = 0; j < i - 1; j++)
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
    if (i < 0)
        return NULL;
    int j;
    LNode *p = L;
    for (j = 0; j < i && p != NULL; j++)
    {
        p = p->next;
    }
    if (p == NULL)
        return NULL;
    else
        return p;
}
// 按值查找
LNode *LocateElem(LinkList L, ElemType e)
{
    LNode *p = L;
    int i = 0;
    while (p != NULL && p->data != e)
    {
        p = p->next;
    }
    return p;
}
int Length(LinkList L)
{
    int len;
    LNode *p = L;
    for (len = 0; p != NULL; len++)
    {
        p = p->next;
    }
    return len;
}
// 头插法建立单链表 ，每次将元素插入表头，对头节点进行后插操作
// 返回一个指向单链表的头指针
LinkList List_HeadInsert(LinkList &L)
{
    LNode *s;
    int e;
    L = (LinkList)malloc(sizeof(LNode)); //(LNode)意义相同 不过这里强调的是链表的头指针
    L->next = NULL;
    scanf("%d", &e);
    while (e != 9999)
    {
        s = (LNode *)malloc(sizeof(LNode));
        s->data = e;
        s->next = L->next;
        L->next = s;
        scanf("%d", &e);
    }
    return L;
}
// 尾插法
LinkList List_TailInsert(LinkList &L)
{
    int e;
    L = (LinkList)malloc(sizeof(LNode)); //(LNode)意义相同 不过这里强调的是链表的头指针
    L->next = NULL;
    LNode *s, *r = L; // r指向表尾的指针 目前表尾指针为头指针

    scanf("%d", &e);
    while (e != 9999)
    {
        s = (LNode *)malloc(sizeof(LNode));
        s->data = e;
        r->next = s;
        r = s;
        scanf("%d", &e);
    }
    r->next = NULL; // 在输入结束之后设置尾结点的最终指向
    return L;
}
int main()
{
    LinkList L;
    InitList(L);
    isEmpty(L);
    InsertNextNode(L, 5);
    LinkInsert(L, 1, 3);
}
