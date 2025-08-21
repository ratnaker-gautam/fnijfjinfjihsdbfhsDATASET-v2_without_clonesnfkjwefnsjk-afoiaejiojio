//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 100000

typedef struct Element {
    int data;
    struct Element* next;
} Element;

Element* create_list(int* arr) {
    int i;
    Element* head = NULL, *new_node;

    for (i = 0; i < SIZE; i++) {
        new_node = (Element*) malloc(sizeof(Element));
        new_node->data = arr[i];
        new_node->next = head;
        head = new_node;
    }

    return head;
}

bool linear_search(Element* head, int key) {
    Element* current = head;

    while (current != NULL) {
        if (current->data == key) {
            printf("Element %d found at position %ld\n", key, (long) (current - head) + 1);
            return true;
        }
        current = current->next;
    }

    printf("Element %d not found\n", key);
    return false;
}

void binary_search(Element** head, int key) {
    Element* left = *head, *right = NULL, *mid;
    bool found = false;

    while (left != NULL && right != NULL) {
        mid = (Element*) malloc(sizeof(Element));

        mid->next = NULL;

        if (left->data > key) {
            right = left;
            left = mid;
        } else {
            mid->next = right;
            left = mid;
        }

        free(mid);

        if (left->data == key) {
            printf("Element %d found at position %ld\n", key, (long) (left - *head) / sizeof(Element) + 1);
            found = true;
            break;
        }
    }

    if (!found) {
        printf("Element %d not found\n", key);
    }
}

int main() {
    int arr[SIZE];
    int i, key;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Element* head = create_list(arr);

    printf("Unsorted List:\n");
    print_list(head);

    printf("\nEnter the element to search: ");
    scanf("%d", &key);

    linear_search(head, key);

    printf("\nSorted List:\n");

    Element* temp = head;

    while (temp != NULL) {
        Element* next = temp->next;

        if (next != NULL && temp->data > next->data) {
            int temp_data = temp->data;
            temp->data = next->data;
            next->data = temp_data;
        }

        temp = next;
    }

    print_list(head);

    binary_search(&head, key);

    return 0;
}

void print_list(Element* head) {
    Element* current = head;

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}