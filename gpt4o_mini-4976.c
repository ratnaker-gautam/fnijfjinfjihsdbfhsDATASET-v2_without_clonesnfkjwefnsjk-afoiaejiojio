//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct DreamNode {
    char dream[256];
    struct DreamNode* next;
} DreamNode;

DreamNode* create_node(const char* dream) {
    DreamNode* new_node = (DreamNode*)malloc(sizeof(DreamNode));
    if (!new_node) {
        perror("Could not allocate memory for dream node");
        exit(EXIT_FAILURE);
    }
    strcpy(new_node->dream, dream);
    new_node->next = NULL;
    return new_node;
}

void add_dream(DreamNode** head, const char* dream) {
    DreamNode* new_node = create_node(dream);
    if (*head == NULL) {
        *head = new_node;
    } else {
        DreamNode* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void print_dreams(DreamNode* head) {
    DreamNode* current = head;
    printf("In the garden of surreal dreams:\n");
    while (current != NULL) {
        printf("~ %s ~\n", current->dream);
        current = current->next;
    }
}

void delete_dream(DreamNode** head, const char* dream) {
    DreamNode* current = *head;
    DreamNode* previous = NULL;

    while (current != NULL && strcmp(current->dream, dream) != 0) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("The dream '%s' is lost forever in the abyss!\n", dream);
        return;
    }

    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }
    free(current);
    printf("The dream '%s' has been released into the surreal void.\n", dream);
}

void free_dreams(DreamNode* head) {
    DreamNode* current = head;
    DreamNode* next;
    
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    DreamNode* my_dreams = NULL;

    add_dream(&my_dreams, "Flying on the wings of forgotten memories");
    add_dream(&my_dreams, "Dancing with shadows under a neon moon");
    add_dream(&my_dreams, "Conversing with the clouds of yesterday");
    add_dream(&my_dreams, "Chasing rainbows through the hallways of time");

    print_dreams(my_dreams);

    delete_dream(&my_dreams, "Dancing with shadows under a neon moon");
    print_dreams(my_dreams);

    delete_dream(&my_dreams, "Living in a world of kaleidoscopic whispers");
    
    add_dream(&my_dreams, "Swimming with the stars in the ocean of night");
    print_dreams(my_dreams);

    printf("As the sun sets and dreams fade away...\n");

    free_dreams(my_dreams);
    
    return 0;
}