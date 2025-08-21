//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;
} node_t;

typedef struct stack {
    node_t *top;
} stack_t;

void push(stack_t *stack, int data) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = stack->top;
    stack->top = new_node;
}

int pop(stack_t *stack) {
    if (stack->top == NULL) {
        return -1;
    }

    int data = stack->top->data;
    node_t *temp = stack->top;
    stack->top = stack->top->next;
    free(temp);

    return data;
}

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    stack_t tower_a, tower_b, tower_c;
    tower_a.top = NULL;
    tower_b.top = NULL;
    tower_c.top = NULL;

    for (int i = n; i >= 1; i--) {
        push(&tower_a, i);
    }

    printf("Initial state:\n");
    printf("Tower A: ");
    node_t *temp = tower_a.top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");

    printf("Tower B: ");
    temp = tower_b.top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");

    printf("Tower C: ");
    temp = tower_c.top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n\n");

    move_disks(n, &tower_a, &tower_c, &tower_b);

    printf("Final state:\n");
    printf("Tower A: ");
    temp = tower_a.top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");

    printf("Tower B: ");
    temp = tower_b.top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");

    printf("Tower C: ");
    temp = tower_c.top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");

    return 0;
}

void move_disks(int n, stack_t *tower_a, stack_t *tower_c, stack_t *tower_b) {
    if (n == 1) {
        int disk = pop(tower_a);
        push(tower_c, disk);
        printf("Move disk %d from Tower A to Tower C\n", disk);
        return;
    }

    move_disks(n - 1, tower_a, tower_b, tower_c);
    int disk = pop(tower_a);
    push(tower_c, disk);
    printf("Move disk %d from Tower A to Tower C\n", disk);
    move_disks(n - 1, tower_b, tower_c, tower_a);
}