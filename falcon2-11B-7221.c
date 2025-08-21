//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

typedef struct stack_node {
    int data;
    struct stack_node *next;
} StackNode;

typedef struct stack {
    StackNode *top;
} Stack;

int main() {
    Stack *stack1, *stack2, *stack3;
    int disk1, disk2, disk3;

    stack1 = (Stack *)malloc(sizeof(Stack));
    stack2 = (Stack *)malloc(sizeof(Stack));
    stack3 = (Stack *)malloc(sizeof(Stack));

    if (stack1 == NULL || stack2 == NULL || stack3 == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    stack1->top = NULL;
    stack2->top = NULL;
    stack3->top = NULL;

    disk1 = 3;
    disk2 = 2;
    disk3 = 1;

    printf("Tower of Hanoi problem with 3 disks:\n");

    moveDisks(stack1, stack2, stack3, disk1, disk2, disk3);

    printf("Final configuration:\n");
    printStack(stack1);
    printStack(stack2);
    printStack(stack3);

    return 0;
}

void moveDisks(Stack *stack1, Stack *stack2, Stack *stack3, int disk1, int disk2, int disk3) {
    if (disk1 == 1) {
        moveDisk(stack1, stack2, disk1);
    } else if (disk1 == 2) {
        moveDisk(stack1, stack3, disk1);
    } else {
        moveDisk(stack2, stack3, disk1);
        moveDisk(stack1, stack3, disk2);
        moveDisk(stack2, stack1, disk3);
    }
}

void moveDisk(Stack *stack1, Stack *stack2, int disk) {
    StackNode *diskNode = malloc(sizeof(StackNode));

    if (diskNode == NULL) {
        printf("Memory allocation failed\n");
        return;
    }

    diskNode->data = disk;
    diskNode->next = stack1->top;
    stack1->top = diskNode;

    while (stack2->top!= NULL) {
        diskNode = stack2->top;
        stack2->top = diskNode->next;
        free(diskNode);
    }

    stack2->top = diskNode;
}

void printStack(Stack *stack) {
    StackNode *node = stack->top;

    while (node!= NULL) {
        printf("%d ", node->data);
        node = node->next;
    }

    printf("\n");
}