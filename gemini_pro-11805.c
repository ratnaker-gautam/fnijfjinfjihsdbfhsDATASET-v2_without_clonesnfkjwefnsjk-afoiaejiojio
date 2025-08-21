//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 50000
#define MAX_WORD_LEN 200

typedef struct node {
    char* word;
    struct node *next;
} node;

node* create_node(char* word) {
    node* new_node = malloc(sizeof(node));
    new_node->word = strdup(word);
    new_node->next = NULL;
    return new_node;
}

void insert_word(node** head, char* word) {
    if (*head == NULL) {
        *head = create_node(word);
    } else {
        node* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = create_node(word);
    }
}

bool check_spelling(node* head, char* word) {
    if (head == NULL) {
        return false;
    } else {
        node* current = head;
        while (current != NULL) {
            if (strcmp(current->word, word) == 0) {
                return true;
            }
            current = current->next;
        }
        return false;
    }
}

void free_list(node* head) {
    if (head == NULL) {
        return;
    } else {
        node* current = head;
        while (current != NULL) {
            node* next = current->next;
            free(current->word);
            free(current);
            current = next;
        }
    }
}

int main() {
    node* head = NULL;
    FILE* fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error opening dictionary file.\n");
        return EXIT_FAILURE;
    } else {
        char buffer[MAX_WORD_LEN];
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
            char* word = strtok(buffer, " \n");
            if (word != NULL) {
                insert_word(&head, word);
            }
        }
        fclose(fp);
    }

    while (true) {
        printf("Enter a word to check spelling (or q to quit): ");
        char buffer[MAX_WORD_LEN];
        scanf("%s", buffer);
        if (strcmp(buffer, "q") == 0) {
            break;
        } else {
            if (check_spelling(head, buffer)) {
                printf("%s is spelled correctly.\n", buffer);
            } else {
                printf("%s is spelled incorrectly.\n", buffer);
            }
        }
    }

    free_list(head);
    return EXIT_SUCCESS;
}