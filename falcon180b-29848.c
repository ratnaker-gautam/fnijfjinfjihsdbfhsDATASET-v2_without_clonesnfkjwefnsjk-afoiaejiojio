//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int data;
    struct node* next;
} node;

node* create_node(int data) {
    node* new_node = (node*)malloc(sizeof(node));
    if (new_node == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

void print_list(node* head) {
    while (head!= NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main() {
    int n, i;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    node* source = NULL;
    node* target = NULL;
    node* auxiliary = NULL;

    for (i = n; i >= 1; i--) {
        source = create_node(i);
        if (target == NULL) {
            target = create_node(0);
        } else {
            auxiliary = target;
            target = create_node(0);
            target->next = auxiliary;
        }
    }

    printf("Initial configuration:\n");
    print_list(source);

    move_disks(n, source, target, auxiliary);

    printf("Final configuration:\n");
    print_list(target);

    return 0;
}

void move_disks(int n, node* source, node* target, node* auxiliary) {
    if (n == 1) {
        printf("Move disk 1 from %p to %p\n", source, target);
        target->data = source->data;
        source = NULL;
        return;
    }

    move_disks(n - 1, source, auxiliary, target);

    printf("Move disk %d from %p to %p\n", n, source, target);
    target->data = source->data;
    source = NULL;
}