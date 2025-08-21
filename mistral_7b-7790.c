//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 30

typedef struct Word {
    char str[WORD_LENGTH];
    struct Word *next;
} Word;

Word *create_list(const char *filename) {
    FILE *fp = fopen(filename, "r");
    Word *head = NULL, *current;

    if (fp == NULL) {
        perror("Error opening file.");
        exit(EXIT_FAILURE);
    }

    while (fgets(current->str, WORD_LENGTH, fp) != NULL) {
        current = (Word *)malloc(sizeof(Word));
        strcpy(current->str, strchr(current->str, '\n') + 1);
        current->next = head;
        head = current;
    }

    fclose(fp);
    return head;
}

void print_words(Word *head) {
    Word *current = head;

    while (current != NULL) {
        printf("%s ", current->str);
        current = current->next;
    }

    printf("\n");
}

int main() {
    clock_t start, end;
    double elapsed_time;
    Word *words = NULL;

    start = clock();
    words = create_list("words.txt");
    print_words(words);
    end = clock();

    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken: %.6f seconds\n", elapsed_time);

    free_list(words);
    return 0;
}

void free_list(Word *head) {
    Word *current, *next;

    current = head;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}