//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct node {
    int val;
    struct node *next;
} node_t;

typedef struct list {
    node_t *head;
    node_t *tail;
} list_t;

list_t *create_list(void) {
    list_t *list = malloc(sizeof(*list));
    if (list == NULL) {
        return NULL;
    }
    list->head = list->tail = NULL;
    return list;
}

void free_list(list_t *list) {
    node_t *current = list->head;
    while (current != NULL) {
        node_t *next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

bool insert_node(list_t *list, int val) {
    node_t *new_node = malloc(sizeof(*new_node));
    if (new_node == NULL) {
        return false;
    }
    new_node->val = val;
    new_node->next = NULL;
    if (list->head == NULL) {
        list->head = list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    return true;
}

void print_list(list_t *list) {
    node_t *current = list->head;
    while (current != NULL) {
        printf("%d ", current->val);
        current = current->next;
    }
    printf("\n");
}

void merge_sort(list_t *list) {
    if (list->head == NULL || list->head == list->tail) {
        return;
    }

    list_t *left_list = create_list();
    list_t *right_list = create_list();
    node_t *slow = list->head;
    node_t *fast = list->head->next;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    while (list->head != slow->next) {
        insert_node(left_list, list->head->val);
        list->head = list->head->next;
    }
    while (list->head != NULL) {
        insert_node(right_list, list->head->val);
        list->head = list->head->next;
    }

    merge_sort(left_list);
    merge_sort(right_list);

    list->head = NULL;
    list->tail = NULL;

    node_t *left_current = left_list->head;
    node_t *right_current = right_list->head;

    while (left_current != NULL && right_current != NULL) {
        if (left_current->val <= right_current->val) {
            insert_node(list, left_current->val);
            left_current = left_current->next;
        } else {
            insert_node(list, right_current->val);
            right_current = right_current->next;
        }
    }

    while (left_current != NULL) {
        insert_node(list, left_current->val);
        left_current = left_current->next;
    }

    while (right_current != NULL) {
        insert_node(list, right_current->val);
        right_current = right_current->next;
    }

    free_list(left_list);
    free_list(right_list);
}

int main(void) {
    list_t *list = create_list();
    if (list == NULL) {
        return EXIT_FAILURE;
    }

    insert_node(list, 5);
    insert_node(list, 3);
    insert_node(list, 1);
    insert_node(list, 2);
    insert_node(list, 4);

    printf("Unsorted list: ");
    print_list(list);

    merge_sort(list);

    printf("Sorted list: ");
    print_list(list);

    free_list(list);
    return EXIT_SUCCESS;
}