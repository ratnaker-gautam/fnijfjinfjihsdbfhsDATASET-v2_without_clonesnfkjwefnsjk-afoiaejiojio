//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct word_count {
    char* word;
    int count;
    struct word_count* next;
} word_count;

word_count* create_word_count(char* word) {
    word_count* wc = malloc(sizeof(word_count));
    wc->word = strdup(word);
    wc->count = 1;
    wc->next = NULL;
    return wc;
}

void add_word_count(word_count** head, char* word) {
    word_count* wc = *head;
    if (wc == NULL) {
        *head = create_word_count(word);
        return;
    }
    while (wc != NULL) {
        if (strcmp(wc->word, word) == 0) {
            wc->count++;
            return;
        }
        wc = wc->next;
    }
    wc = *head;
    *head = create_word_count(word);
    (*head)->next = wc;
}

void print_word_counts(word_count* head) {
    word_count* wc = head;
    while (wc != NULL) {
        printf("%s: %d\n", wc->word, wc->count);
        wc = wc->next;
    }
}

void free_word_counts(word_count* head) {
    word_count* wc = head;
    word_count* next;
    while (wc != NULL) {
        next = wc->next;
        free(wc->word);
        free(wc);
        wc = next;
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s file\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    char buffer[1024];
    word_count* head = NULL;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char* word = strtok(buffer, " \t\n");
        while (word != NULL) {
            add_word_count(&head, word);
            word = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    print_word_counts(head);

    free_word_counts(head);

    return EXIT_SUCCESS;
}