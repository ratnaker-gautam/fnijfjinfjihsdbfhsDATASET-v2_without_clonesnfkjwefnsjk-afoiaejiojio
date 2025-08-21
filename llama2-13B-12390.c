//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SORT_ALGO "SORT_ALGO"
#define SORT_COUNT 10

typedef struct {
    int data;
    struct node *next;
} node_t;

typedef struct {
    int data;
    node_t *next;
} list_t;

void sort_list(list_t *list) {
    int i, j, temp;
    node_t *slow, *fast;

    for (i = 0; i < SORT_COUNT; i++) {
        slow = list->next;
        fast = slow->next;

        while (fast != NULL) {
            if (slow->data > fast->data) {
                temp = slow->data;
                slow->data = fast->data;
                fast->data = temp;
            }

            slow = slow->next;
            fast = fast->next;
        }
    }
}

int main() {
    srand(time(NULL));

    list_t *list = NULL;
    for (int i = 0; i < 10; i++) {
        node_t *node = malloc(sizeof(node_t));
        node->data = rand() % 100;
        node->next = NULL;

        if (list == NULL) {
            list = node;
        } else {
            list->next = node;
        }
    }

    printf("Original List: ");
    print_list(list);

    sort_list(list);

    printf("\nSorted List: ");
    print_list(list);

    return 0;
}

void print_list(list_t *list) {
    if (list == NULL) {
        printf("List is empty\n");
        return;
    }

    printf("%d ", list->data);
    list = list->next;

    while (list != NULL) {
        printf("%d ", list->data);
        list = list->next;
    }

    printf("\n");
}