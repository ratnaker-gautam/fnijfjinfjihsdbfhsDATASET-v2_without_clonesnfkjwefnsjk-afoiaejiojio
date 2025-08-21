//LLAMA2-13B DATASET v1.0 Category: Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAX_DEPTH 5

typedef struct node {
    char word[MAX_LENGTH];
    int frequency;
    struct node* next;
} Node;

typedef struct stack {
    Node* top;
} Stack;

void push(Stack* stack, char word[MAX_LENGTH]) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    strcpy(new_node->word, word);
    new_node->frequency = 1;
    new_node->next = NULL;
    if (stack->top == NULL) {
        stack->top = new_node;
    } else {
        stack->top->next = new_node;
    }
    stack->top = new_node;
}

void pop(Stack* stack) {
    Node* temp = stack->top;
    stack->top = stack->top->next;
    free(temp);
}

void print_stack(Stack* stack) {
    Node* current = stack->top;
    while (current != NULL) {
        printf("%s (%d)\n", current->word, current->frequency);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));
    Stack* stack = (Stack*) malloc(sizeof(Stack));

    char words[] = "The quick brown fox jumps over the lazy dog";
    char word[MAX_LENGTH];
    int i;

    for (i = 0; i < strlen(words); i++) {
        word[i] = words[i];
        push(stack, word);
    }

    print_stack(stack);

    while (stack->top != NULL) {
        pop(stack);
    }

    print_stack(stack);

    return 0;
}