//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_DEPTH 10
#define MAX_LINE_LENGTH 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    int line_number;
    int depth;
    struct Node* next;
} Node;

Node* head = NULL;

void print_stack(Node* node) {
    if (node == NULL) {
        printf("Stack is empty.\n");
        return;
    }

    for (Node* current = head; current != node; current = current->next) {
        printf("%s:%d\n", current->name, current->line_number);
    }

    printf("%s:%d (current function)\n", __func__, __LINE__);
    printf("%s:%d (main function)\n", __FILE__, __LINE__);
}

void push_node(char* function_name, int line_number, int depth) {
    Node* new_node = (Node*) malloc(sizeof(Node));

    strcpy(new_node->name, function_name);
    new_node->line_number = line_number;
    new_node->depth = depth;
    new_node->next = head;

    head = new_node;
}

void pop_node() {
    if (head == NULL) {
        printf("Stack is empty.\n");
        return;
    }

    Node* temp = head;
    head = head->next;
    free(temp);
}

void function1() {
    push_node(__FUNCTION__, __LINE__, 1);

    printf("Function 1 started.\n");

    function2();

    printf("Function 1 ended.\n");

    pop_node();
}

void function2() {
    push_node(__FUNCTION__, __LINE__, 2);

    printf("Function 2 started.\n");

    function3();

    printf("Function 2 ended.\n");

    pop_node();
}

void function3() {
    push_node(__FUNCTION__, __LINE__, 3);

    printf("Function 3 started.\n");

    function4();

    printf("Function 3 ended.\n");

    pop_node();
}

void function4() {
    push_node(__FUNCTION__, __LINE__, 4);

    printf("Function 4 started.\n");

    push_node(__FUNCTION__, __LINE__, 5);

    printf("Function 4.1 started.\n");

    // Do some work here

    printf("Function 4.1 ended.\n");

    pop_node();

    printf("Function 4 ended.\n");

    pop_node();
}

int main() {
    push_node(__FUNCTION__, __LINE__, 0);

    function1();

    printf("Stack:\n");
    print_stack(head);

    pop_node();

    return 0;
}