//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct node {
    int data;
    struct node* next;
} Node;

Node* create_node(int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

Node* insert_at_end(Node* head, int data) {
    Node* new_node = create_node(data);
    if (head == NULL) {
        head = new_node;
    } else {
        Node* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    return head;
}

void print_list(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

Node* generate_random_list(int size) {
    srand(time(NULL));
    Node* head = NULL;
    for (int i = 0; i < size; i++) {
        head = insert_at_end(head, rand() % 10);
    }
    return head;
}

int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

int main() {
    int size = 5;
    Node* list = generate_random_list(size);
    printf("Random List: ");
    print_list(list);
    int number = rand() % 10 + 1;
    printf("Factorial of %d is %d\n", number, factorial(number));
    free_list(list);
    return 0;
}

void free_list(Node* head) {
    Node* current = head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
}