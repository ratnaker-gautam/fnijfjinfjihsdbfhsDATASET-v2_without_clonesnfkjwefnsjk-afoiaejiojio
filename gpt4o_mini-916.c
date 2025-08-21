//GPT-4o-mini DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_DISKS 10
#define MAX_TOWERS 3
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_NAME_LENGTH];
} Tower;

typedef struct {
    int disks[MAX_DISKS];
    int top;
} Stack;

void initializeTower(Tower *tower, const char *name, const char *description) {
    strncpy(tower->name, name, MAX_NAME_LENGTH);
    strncpy(tower->description, description, MAX_NAME_LENGTH);
}

void initializeStack(Stack *stack) {
    stack->top = -1;
}

int isFull(Stack *stack) {
    return stack->top == MAX_DISKS - 1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

void push(Stack *stack, int disk) {
    if (!isFull(stack)) {
        stack->disks[++stack->top] = disk;
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->disks[stack->top--];
    }
    return -1; // Error code for empty stack
}

void printStack(Stack *stack) {
    if (isEmpty(stack)) {
        printf("   |   \n");
        return;
    }
    for (int i = stack->top; i >= 0; i--) {
        printf("  %d  \n", stack->disks[i]);
    }
    for (int i = stack->top + 1; i < MAX_DISKS; i++) {
        printf("   |   \n");
    }
}

void moveDisk(Tower *source, Tower *target, Stack *srcStack, Stack *tgtStack) {
    int disk = pop(srcStack);
    if (disk != -1) {
        push(tgtStack, disk);
        printf("Transferring disk %d from %s to %s...\n", disk, source->name, target->name);
    }
}

void hanoi(int n, Tower *source, Tower *target, Tower *auxiliary, Stack *srcStack, Stack *tgtStack, Stack *auxStack) {
    if (n == 1) {
        moveDisk(source, target, srcStack, tgtStack);
        return;
    }
    hanoi(n - 1, source, auxiliary, target, srcStack, auxStack, tgtStack);
    moveDisk(source, target, srcStack, tgtStack);
    hanoi(n - 1, auxiliary, target, source, auxStack, tgtStack, srcStack);
}

int main() {
    Tower towers[MAX_TOWERS];
    Stack stacks[MAX_TOWERS];
    int n;

    initializeTower(&towers[0], "NeonLight", "The source tower bathed in neon glow.");
    initializeTower(&towers[1], "ShadowBase", "The target tower lurking in darkness.");
    initializeTower(&towers[2], "CyberCore", "The auxiliary tower filled with data streams.");

    for (int i = 0; i < MAX_TOWERS; i++) {
        initializeStack(&stacks[i]);
    }

    printf("Enter the number of disks (1 - %d): ", MAX_DISKS);
    scanf("%d", &n);

    for (int i = n; i >= 1; i--) {
        push(&stacks[0], i); // Push disks onto the source tower
    }

    printf("\nStarting the Cyberpunk Tower of Hanoi with %d disks...\n\n", n);
    printf("Initial State:\n");
    for (int i = 0; i < MAX_TOWERS; i++) {
        printf("%s (%s):\n", towers[i].name, towers[i].description);
        printStack(&stacks[i]);
        printf("\n");
    }

    hanoi(n, &towers[0], &towers[1], &towers[2], &stacks[0], &stacks[1], &stacks[2]);

    printf("\nFinal State:\n");
    for (int i = 0; i < MAX_TOWERS; i++) {
        printf("%s (%s):\n", towers[i].name, towers[i].description);
        printStack(&stacks[i]);
        printf("\n");
    }

    printf("Operation complete. All disks moved to %s.\n", towers[1].name);
    return 0;
}