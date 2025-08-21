//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *word;
    int count;
    struct node *next;
} node_t;

void add_word(node_t **head, char *word) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = *head;
    *head = new_node;
}

void count_words(node_t **head, char *text) {
    char *token = strtok(text, " .,;:!?\n");
    while (token != NULL) {
        node_t *curr = *head;
        while (curr != NULL) {
            if (strcmp(curr->word, token) == 0) {
                curr->count++;
                break;
            }
            curr = curr->next;
        }
        if (curr == NULL) {
            add_word(head, token);
        }
        token = strtok(NULL, " .,;:!?\n");
    }
}

void print_words(node_t *head) {
    node_t *curr = head;
    while (curr != NULL) {
        printf("%s: %d\n", curr->word, curr->count);
        curr = curr->next;
    }
}

void free_list(node_t *head) {
    node_t *curr = head;
    while (curr != NULL) {
        node_t *next = curr->next;
        free(curr->word);
        free(curr);
        curr = next;
    }
}

int main() {
    node_t *head = NULL;
    char text[] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Maecenas sed ultricies risus, "
                  "vitae luctus nisi. Aliquam erat volutpat. Pellentesque habitant morbi tristique senectus "
                  "et netus et malesuada fames ac turpis egestas. Morbi sem nisl, mattis eget interdum a, "
                  "placerat eu augue. Nunc maximus consectetur felis vitae dignissim. Donec purus lorem, "
                  "pellentesque sed laoreet at, vehicula vel ipsum. Suspendisse potenti. Nam consectetur "
                  "eros nisl, eu porta lacus tincidunt id. Donec massa metus, rhoncus in pellentesque "
                  "sed, ultricies bibendum nisi. Ut placerat accumsan magna, sed posuere tellus interdum "
                  "vitae. Ut bibendum odio sed pretium blandit. Lorem ipsum dolor sit amet, consectetur "
                  "adipiscing elit. Nam velit nisi, venenatis id laoreet eget, fermentum at libero. "
                  "Nullam malesuada purus pretium consectetur aliquet. Nulla sed nisi vulputate, vehicula "
                  "velit id, semper mi. Integer bibendum, dolor in commodo malesuada, massa tellus consectetur "
                  "risus, eu malesuada felis risus id augue. Mauris ut lorem ut felis facilisis feugiat. "
                  "Phasellus id tellus tortor. Pellentesque habitant morbi tristique senectus et netus et "
                  "malesuada fames ac turpis egestas. Ut sit amet est et dolor congue condimentum. Proin "
                  "posuere pellentesque nulla, et volutpat nunc rhoncus sed. Nunc ultricies lacus at dui "
                  "consectetur, at pulvinar nisl aliquet. Nullam id purus fermentum, pellentesque ante nec, "
                  "aliquet justo. Donec at bibendum lectus, in pulvinar purus. Suspendisse at orci velit.";

    count_words(&head, text);
    print_words(head);
    free_list(head);

    return 0;
}