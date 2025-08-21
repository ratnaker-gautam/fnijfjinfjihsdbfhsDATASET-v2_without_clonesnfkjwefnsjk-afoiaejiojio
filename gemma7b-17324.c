//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: brave
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    char data;
    struct Node* next;
} Node;

Node* parse_syntax(char* str) {
    Node* head = NULL;
    Node* tail = NULL;
    char* p = str;
    while (*p) {
        switch (*p) {
            case '(':
                tail = insert_node(head, tail, *p);
                break;
            case ')':
                tail = remove_node(head, tail, *p);
                break;
            default:
                tail = insert_node(head, tail, *p);
                break;
        }
        p++;
    }
    return head;
}

void insert_node(Node* head, Node* tail, char data) {
    Node* new_node = malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    if (head == NULL) {
        head = new_node;
    } else {
        tail->next = new_node;
    }
    tail = new_node;
}

void remove_node(Node* head, Node* tail, char data) {
    Node* prev = NULL;
    Node* current = head;
    while (current) {
        if (current->data == data) {
            if (prev) {
                prev->next = current->next;
            } else {
                head = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
    return;
}

int main() {
    char* str = "((())())";
    Node* head = parse_syntax(str);
    return 0;
}