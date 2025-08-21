//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

void parse_syntax(char* str) {
    Node* head = NULL;
    Node* tail = NULL;
    char* ptr = str;
    char ch;

    while ((ch = *ptr) != '\0') {
        switch (ch) {
            case '(':
                head = tail = malloc(sizeof(Node));
                head->data = ++tail->data;
                break;
            case ')':
                tail->next = malloc(sizeof(Node));
                tail = tail->next;
                tail->data = ++head->data;
                break;
            default:
                tail->data = ch - 'a' + 1;
                tail = tail->next = malloc(sizeof(Node));
                head->data = ++tail->data;
                break;
        }
        ptr++;
    }

    printf("The parsed syntax is:\n");
    print_list(head);
}

void print_list(Node* head) {
    Node* ptr = head;
    while (ptr) {
        printf("%d ", ptr->data);
        ptr = ptr->next;
    }
    printf("\n");
}

int main() {
    parse_syntax("((ab)c)");
    parse_syntax("abc)");
    parse_syntax("()(())");
    return 0;
}