//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct node {
    char word[MAX_WORD_LENGTH + 1];
    int count;
    struct node *next;
} Node;

Node *head[MAX_WORDS];
int num_words = 0;

void add_word(const char *word) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    strncpy(new_node->word, word, MAX_WORD_LENGTH);
    new_node->count = 1;
    new_node->next = NULL;

    if (num_words == MAX_WORDS) {
        Node *new_list = (Node *)malloc(sizeof(Node));
        if (new_list == NULL) {
            free(new_node);
            printf("Memory allocation failed.\n");
            return;
        }

        new_list->word[0] = '\0';
        new_list->count = 0;
        new_list->next = head[num_words];
        head[num_words] = new_list;
        num_words++;
    } else {
        Node *current = head[num_words];
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_node;
    }

    num_words++;
}

int main() {
    Node *current = head[0];
    int words_count = 0;
    char text[10000];
    printf("Enter text to count word frequency: ");
    fgets(text, sizeof(text), stdin);

    char *word = strtok(text, " \n\t");
    while (word!= NULL) {
        add_word(word);
        word = strtok(NULL, " \n\t");
    }

    printf("Word frequency count:\n");
    Node *current_list = head[0];
    while (current_list!= NULL) {
        printf("%s - %d\n", current_list->word, current_list->count);
        current_list = current_list->next;
    }

    return 0;
}