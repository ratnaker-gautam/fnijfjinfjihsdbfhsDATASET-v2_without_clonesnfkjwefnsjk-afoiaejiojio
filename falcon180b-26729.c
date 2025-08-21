//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

struct record {
    int id;
    char name[50];
};

struct node {
    struct record data;
    int next;
};

struct node *table[MAX_SIZE];

void init_table() {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        table[i] = NULL;
    }
}

void insert(int id, char *name) {
    int index = id % MAX_SIZE;
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data.id = id;
    strcpy(new_node->data.name, name);
    new_node->next = table[index];
    table[index] = new_node;
}

void search(int id) {
    int index = id % MAX_SIZE;
    struct node *current_node = table[index];
    while (current_node!= NULL) {
        if (current_node->data.id == id) {
            printf("ID: %d, Name: %s\n", current_node->data.id, current_node->data.name);
            return;
        }
        current_node = current_node->next;
    }
    printf("Record not found.\n");
}

int main() {
    init_table();
    int choice, id, index;
    char name[50];
    while (1) {
        printf("1. Insert\n2. Search\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Enter ID: ");
            scanf("%d", &id);
            printf("Enter name: ");
            scanf("%s", name);
            insert(id, name);
            break;
        case 2:
            printf("Enter ID to search: ");
            scanf("%d", &id);
            search(id);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}