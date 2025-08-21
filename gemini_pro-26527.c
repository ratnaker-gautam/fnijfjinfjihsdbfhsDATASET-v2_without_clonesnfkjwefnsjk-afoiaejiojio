//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct word_node {
    char *word;
    int count;
    struct word_node *next;
} word_node;

typedef struct word_list {
    word_node *head;
    word_node *tail;
} word_list;

void word_list_init(word_list *list) {
    list->head = list->tail = NULL;
}

void word_list_insert(word_list *list, char *word) {
    word_node *new_node = malloc(sizeof(word_node));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
}

void word_list_increment(word_list *list, char *word) {
    word_node *current = list->head;

    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            current->count++;
            return;
        }
        current = current->next;
    }

    word_list_insert(list, word);
}

void word_list_print(word_list *list) {
    word_node *current = list->head;

    while (current != NULL) {
        printf("%s: %d\n", current->word, current->count);
        current = current->next;
    }
}

void word_list_free(word_list *list) {
    word_node *current = list->head;
    word_node *next;

    while (current != NULL) {
        next = current->next;
        free(current->word);
        free(current);
        current = next;
    }
}

int main() {
    word_list word_list;
    char *text = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed ut perspiciatis unde omnis iste natus error sit voluptatem accusantium doloremque laudantium, totam rem aperiam, eaque ipsa quae ab illo inventore veritatis et quasi architecto beatae vitae dicta sunt explicabo. Nemo enim ipsam voluptatem quia voluptas sit aspernatur aut odit aut fugit, sed quia consequuntur magni dolores eos qui ratione voluptatem sequi nesciunt. Neque porro quisquam est, qui dolorem ipsum quia dolor sit amet, consectetur, adipisci velit, sed quia non numquam eius modi tempora incidunt ut labore et dolore magnam aliquam quaerat voluptatem. Ut enim ad minima veniam, quis nostrum exercitationem ullam corporis suscipit laboriosam, nisi ut aliquid ex ea commodi consequatur? Quis autem vel eum iure reprehenderit qui in ea voluptate velit esse quam nihil molestiae consequatur, vel illum qui dolorem eum fugiat quo voluptas nulla pariatur?";

    word_list_init(&word_list);

    char *token = strtok(text, " ,.");
    while (token != NULL) {
        word_list_increment(&word_list, token);
        token = strtok(NULL, " ,.");
    }

    word_list_print(&word_list);

    word_list_free(&word_list);

    return 0;
}