//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define K 1024
#define PAUSE() printf("Press Enter to travel."); fgetc(stdin);
#define NO_FUTURE() printf("You cannot travel to the future.\n");

typedef struct node {
    int year;
    char *desc;
    struct node *next;
} node_t;

void free_list(node_t *head) {
    node_t *curr = head;
    while (curr != NULL) {
        node_t *next = curr->next;
        free(curr->desc);
        free(curr);
        curr = next;
    }
}

void print_list(node_t *head) {
    node_t *curr = head;
    while (curr != NULL) {
        printf("%d: %s\n", curr->year, curr->desc);
        curr = curr->next;
    }
}

void travel_back(node_t **head) {
    if (*head == NULL) {
        printf("No history to travel back to.\n");
        return;
    }
    node_t *curr = *head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    int year = curr->year;
    char *desc = curr->desc;
    free(curr);
    *head = (*head)->next;
    printf("Traveled back to %d: %s\n", year, desc);
}

void travel_forward(node_t **head, int year, char *desc) {
    if (year < (*head)->year) {
        NO_FUTURE();
        return;
    }
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->year = year;
    new_node->desc = strdup(desc);
    new_node->next = NULL;
    node_t *curr = *head;
    while (curr->next != NULL && curr->next->year < year) {
        curr = curr->next;
    }
    new_node->next = curr->next;
    curr->next = new_node;
    printf("Traveled forward to %d: %s\n", year, desc);
}

int main() {
    srand(time(NULL));
    node_t *head = NULL;
    int choice = 0;
    while (choice != 4) {
        printf("\nTime Travel Simulator\n");
        printf("1. Travel Back\n");
        printf("2. Travel Forward\n");
        printf("3. View History\n");
        printf("4. Quit\n");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                PAUSE();
                travel_back(&head);
                break;
            case 2:
                int year = 0;
                char desc[K];
                printf("Enter year: ");
                scanf("%d", &year);
                printf("Enter description: ");
                scanf("%s", desc);
                PAUSE();
                travel_forward(&head, year, desc);
                break;
            case 3:
                print_list(head);
                PAUSE();
                break;
            case 4:
                free_list(head);
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}