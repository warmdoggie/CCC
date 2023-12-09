#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int front, rear;
    int quelen;
} CircularQueue;

void initializeQueue(CircularQueue* queue) {
    queue->front = queue->rear = -1;
    queue->quelen = 0;
}

int isFull(CircularQueue* queue, int m) {
    return (queue->rear + 1) % m == queue->front && queue->quelen == m - 1;
}

int isEmpty(CircularQueue* queue) {
    return queue->quelen == 0;
}

void enqueue(CircularQueue* queue, int value, int m) {
    if (!isFull(queue, m)) {
        if (isEmpty(queue)) {
            queue->front = queue->rear = 0;
        } else {
            queue->rear = (queue->rear + 1) % m;
        }
        queue->data[queue->rear] = value;
        queue->quelen++;
    } else {
        printf("队列已满，无法入队。\n");
    }
}

int dequeue(CircularQueue* queue, int m) {
    if (!isEmpty(queue)) {
        int value = queue->data[queue->front];
        if (queue->front == queue->rear) {
            queue->front = queue->rear = -1;
        } else {
            queue->front = (queue->front + 1) % m;
        }
        queue->quelen--;
        return value;
    } else {
        printf("队列为空，无法出队。\n");
        return -1;
    }
}

int main() {
    CircularQueue queue;
    int m; // 循环队列的大小
    printf("请输入循环队列的大小: ");
    scanf("%d", &m);
    initializeQueue(&queue);

    int n; // 用户输入的初始元素个数
    printf("请输入初始元素个数: ");
    scanf("%d", &n);

    // 用户输入初始元素
    printf("请输入元素: ");
    for (int i = 0; i < n; i++) {
        int value;
        scanf("%d", &value);
        enqueue(&queue, value, m);
    }

    // 出队列
    printf("出队列的元素: %d\n", dequeue(&queue, m));

    // 入队列
    enqueue(&queue, 4, m);

    return 0;
}
