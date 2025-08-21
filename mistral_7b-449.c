//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Node {
    char name[50];
    int age;
    struct Node* next;
} Node;

void print_list(Node* head) {
    Node* current = head;
    printf("Name\tAge\n------------------\n");
    while (current != NULL) {
        printf("%s\t%d\n", current->name, current->age);
        current = current->next;
    }
}

Node* create_node(const char* name, int age) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    strcpy(new_node->name, name);
    new_node->age = age;
    new_node->next = NULL;
    return new_node;
}

void add_node(Node** head, const char* name, int age) {
    Node* new_node = create_node(name, age);
    Node* current = *head;

    if (*head == NULL) {
        *head = new_node;
        return;
    }

    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}

int main() {
    Node* head = NULL;
    char input_name[50], input_age_str[10];
    int input_age;

    printf("Linked List Operations Example\n");
    printf("--------------------------------\n");

    while (1) {
        printf("\nOptions:\n1. Add a new node\n2. Print the list\n3. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &input_age_str);

        if (input_age_str[0] == '1') {
            printf("Enter name: ");
            scanf("%s", input_name);
            printf("Enter age: ");
            scanf("%d", &input_age);
            add_node(&head, input_name, input_age);
        } else if (input_age_str[0] == '2') {
            print_list(head);
        } else if (input_age_str[0] == '3') {
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    printf("Exiting the program.\n");

    Node* current = head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }

    return 0;
}