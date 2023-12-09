#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void initialize(Stack* stack) {
    stack->top = -1;
}

int isEmpty(Stack* stack) {
    return stack->top == -1;
}

int isFull(Stack* stack) {
    return stack->top == MAX_SIZE - 1;
}

void push(Stack* stack, int value) {
    if (!isFull(stack)) {
        stack->data[++stack->top] = value;
    }
}

int pop(Stack* stack) {
    if (!isEmpty(stack)) {
        return stack->data[stack->top--];
    }
    return -1; // 返回一个特殊值表示栈为空
}

void deleteValue(Stack* stack, int m) {
    Stack tempStack;
    initialize(&tempStack);

    while (!isEmpty(stack)) {
        int value = pop(stack);

        if (value != m) {
            push(&tempStack, value);
        }
    }

    // 将元素重新压回原栈
    while (!isEmpty(&tempStack)) {
        push(stack, pop(&tempStack));
    }
}

int main() {
    Stack stack;
    initialize(&stack);

    int n, m;
    printf("请输入栈内元素的数量: ");
    scanf("%d", &n);

    printf("请输入栈内的元素:\n");
    for (int i = 0; i < n; i++) {
        int value;
        scanf("%d", &value);
        push(&stack, value);
    }

    printf("请输入要删除的元素: ");
    scanf("%d", &m);
    printf("原始栈中的元素: ");
    for (int i = stack.top; i >= 0; i--) {
        printf("%d ", stack.data[i]);
    }

    deleteValue(&stack, m);

    printf("\n删除值为 %d 的元素后的栈: ",m);
    for (int i = 0; i <= stack.top; i++) {
        printf("%d ", stack.data[i]);
    }

    return 0;
}
