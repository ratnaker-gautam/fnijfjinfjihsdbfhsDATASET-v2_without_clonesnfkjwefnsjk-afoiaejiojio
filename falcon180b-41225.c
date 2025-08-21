//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

struct node {
    char data[MAX_SIZE];
    int size;
    struct node* next;
};

struct node* create_node(char data[], int size) {
    struct node* new_node = (struct node*) malloc(sizeof(struct node));
    strcpy(new_node->data, data);
    new_node->size = size;
    new_node->next = NULL;
    return new_node;
}

void insert_node(struct node** head_ref, char data[], int size) {
    struct node* new_node = create_node(data, size);
    struct node* last = *head_ref;
    if (*head_ref == NULL) {
        new_node->next = NULL;
        *head_ref = new_node;
        return;
    }
    while (last->next!= NULL) {
        last = last->next;
    }
    last->next = new_node;
    return;
}

int search_node(struct node* head, char data[], int size) {
    struct node* current = head;
    while (current!= NULL) {
        if (strcmp(current->data, data) == 0 && current->size == size) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void print_list(struct node* node) {
    while (node!= NULL) {
        printf("Data: %s, Size: %d\n", node->data, node->size);
        node = node->next;
    }
}

int main() {
    struct node* head = NULL;
    char data1[] = "hello";
    int size1 = strlen(data1);
    char data2[] = "world";
    int size2 = strlen(data2);
    char data3[] = "programming";
    int size3 = strlen(data3);

    insert_node(&head, data1, size1);
    insert_node(&head, data2, size2);
    insert_node(&head, data3, size3);

    printf("Linked List:\n");
    print_list(head);

    int search_result1 = search_node(head, data1, size1);
    printf("\nSearch Result 1: %d\n", search_result1);

    int search_result2 = search_node(head, data2, size2);
    printf("Search Result 2: %d\n", search_result2);

    int search_result3 = search_node(head, data3, size3);
    printf("Search Result 3: %d\n", search_result3);

    int search_result4 = search_node(head, "not found", 9);
    printf("Search Result 4: %d\n", search_result4);

    return 0;
}