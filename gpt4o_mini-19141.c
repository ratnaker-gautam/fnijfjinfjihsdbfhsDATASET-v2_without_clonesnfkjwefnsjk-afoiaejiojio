//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NODES 10
#define MAX_LEN 50

typedef struct Node {
    char name[MAX_LEN];
    struct Node *next;
} Node;

typedef struct MagicalList {
    Node *head;
    char dream[MAX_LEN];
} MagicalList;

void initMagicalList(MagicalList *list) {
    list->head = NULL;
    sprintf(list->dream, "Ethereal Dreams of Code");
}

Node* createNode(const char* name) {
    Node *node = (Node*)malloc(sizeof(Node));
    if (node) {
        strncpy(node->name, name, MAX_LEN);
        node->next = NULL;
    }
    return node;
}

void insertNode(MagicalList *list, const char *name) {
    Node *new_node = createNode(name);
    if (!new_node) return;

    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node *temp = list->head;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void visualizeList(MagicalList *list) {
    Node *current = list->head;
    printf("\n%s:\n", list->dream);
    printf("    *~~~~~~~~~~~~~*\n");
    while (current) {
        printf("    | %s |\n", current->name);
        current = current->next;
    }
    printf("    *~~~~~~~~~~~~~*\n");
}

void surrealistSurprise(MagicalList *list) {
    if (list->head == NULL) {
        printf("\nThe list is a canvas of emptiness...\n");
        return;
    }

    printf("\nMagical Surrealist Encounter!\n");
    Node *current = list->head;
    srand(time(NULL));

    while (current) {
        int randomEvent = rand() % 3;
        switch (randomEvent) {
            case 0:
                printf("A butterfly with dreams dances around %s.\n", current->name);
                break;
            case 1:
                printf("The shadows whisper secrets to %s.\n", current->name);
                break;
            case 2:
                printf("Time melts as %s floats into oblivion.\n", current->name);
                break;
        }
        current = current->next;
    }
}

void freeList(MagicalList *list) {
    Node *current = list->head;
    Node *nextNode;

    while (current) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
    list->head = NULL;
}

int main() {
    MagicalList list;
    initMagicalList(&list);

    char *names[] = {
        "Ethernal Fox",
        "Whimsical Waterfall",
        "Singing Shadows",
        "Dancing Dreams",
        "Wandering Clouds",
        "Misty Mountains",
        "Lost Memories",
        "Floating Islands",
        "Infinite Echo",
        "Surreal Seas"
    };

    for (int i = 0; i < MAX_NODES; i++) {
        insertNode(&list, names[i]);
    }

    visualizeList(&list);
    surrealistSurprise(&list);
    freeList(&list);

    return 0;
}