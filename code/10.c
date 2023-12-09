#include <stdio.h>
#include <stdlib.h>

// 定义循环链表的结点结构
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// 定义循环链队列结构
typedef struct {
    Node* rear; // 队尾指针
} CircularQueue;

// 初始化循环链队列
void initializeQueue(CircularQueue* queue) {
    queue->rear = NULL;
}


// 从循环链队列中删除一个结点
void dequeue(CircularQueue* queue, int value) {
    if (queue->rear != NULL) {
        Node* current = queue->rear->next;
        Node* prev = queue->rear;

        do {
            if (current->data == value) {
                if (current == queue->rear) {
                    queue->rear = prev;
                }
                prev->next = current->next;
                free(current);
                return;
            }

            prev = current;
            current = current->next;
        } while (current != queue->rear->next);

        printf("元素 %d 不存在于队列中。\n");
    } else {
        printf("队列为空，无法出队。\n");
    }
}

// 打印循环链队列
void printQueue(CircularQueue* queue) {
    if (queue->rear != NULL) {
        Node* current = queue->rear->next;
        printf("队列中的元素: ");
        do {
            printf("%d ", current->data);
            current = current->next;
        } while (current != queue->rear->next);
        printf("\n");
    } else {
        printf("队列为空。\n");
    }
}

// 释放循环链队列中的所有结点
void freeQueue(CircularQueue* queue) {
    if (queue->rear != NULL) {
        Node* current = queue->rear->next;
        while (current != queue->rear) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
        free(current);
    }
    queue->rear = NULL;
}
// 向循环链队列插入一个元素值为x的结点
void enqueue(CircularQueue* queue, int x) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = x;

    if (queue->rear == NULL) {
        newNode->next = newNode; // 创建循环
        queue->rear = newNode;
    } else {
        newNode->next = queue->rear->next; // 新结点指向队首结点
        queue->rear->next = newNode; // 队尾指向新结点
        queue->rear = newNode; // 更新队尾指针
    }
}

int main() {
    CircularQueue queue;
    initializeQueue(&queue);

    int n, x; // 用户输入的初始元素个数和新元素的值
    printf("请输入初始元素个数: ");
    scanf("%d", &n);

    // 用户输入初始元素
    for (int i = 0; i < n; i++) {
        printf("请输入元素 %d: ", i + 1);
        scanf("%d", &x);
        enqueue(&queue, x);
    }

    // 打印队列
    printQueue(&queue);

    // 从队列删除一个元素
    printf("请输入要删除的元素: ");
    scanf("%d", &x);
    dequeue(&queue, x);

    // 打印更新后的队列
    printf("删除一个元素后的队列: ");
    printQueue(&queue);

    // 向队列插入新元素
    printf("请输入要插入的元素: ");
    scanf("%d", &x);
    enqueue(&queue, x);

    // 打印更新后的队列
    printf("插入一个元素后的队列: ");
    printQueue(&queue);

    // 释放队列中的内存
    freeQueue(&queue);

    return 0;
}
