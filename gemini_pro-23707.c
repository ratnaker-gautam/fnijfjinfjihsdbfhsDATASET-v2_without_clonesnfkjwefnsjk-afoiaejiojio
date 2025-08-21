//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: complete
#include <stdlib.h>
#include <stdio.h>

typedef struct linked_list {
    int data;
    struct linked_list *next;
} linked_list;

linked_list *
create_linked_list(int data)
{
    linked_list *new_node = (linked_list *) malloc(sizeof(linked_list));
    if (new_node == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    new_node->data = data;
    new_node->next = NULL;

    return new_node;
}

void
insert_into_linked_list(linked_list *head, int data)
{
    linked_list *new_node = create_linked_list(data);
    linked_list *current = head;

    while (current->next != NULL) {
        current = current->next;
    }

    current->next = new_node;
}

linked_list *
bucket_sort(int *array, int size)
{
    int max_value = array[0];
    int min_value = array[0];

    linked_list **buckets = (linked_list **) malloc(sizeof(linked_list *) * size);
    if (buckets == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < size; i++) {
        if (array[i] > max_value) {
            max_value = array[i];
        } else if (array[i] < min_value) {
            min_value = array[i];
        }
    }

    double interval = (max_value - min_value) / (double) size;

    for (int i = 0; i < size; i++) {
        int bucket_index = (int) ((array[i] - min_value) / interval);

        if (buckets[bucket_index] == NULL) {
            buckets[bucket_index] = create_linked_list(array[i]);
        } else {
            insert_into_linked_list(buckets[bucket_index], array[i]);
        }
    }

    linked_list *sorted_list = NULL;

    for (int i = 0; i < size; i++) {
        linked_list *current = buckets[i];

        while (current != NULL) {
            insert_into_linked_list(sorted_list, current->data);
            current = current->next;
        }
    }

    free(buckets);

    return sorted_list;
}

void
print_linked_list(linked_list *head)
{
    linked_list *current = head;

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}

int
main()
{
    int array[] = {5, 3, 1, 6, 2, 4, 7, 0, 8, 9};
    int size = sizeof(array) / sizeof(int);

    printf("Unsorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");

    linked_list *sorted_list = bucket_sort(array, size);

    printf("Sorted array:\n");
    print_linked_list(sorted_list);

    return 0;
}