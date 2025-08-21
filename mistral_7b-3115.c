//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_CHAR];
    int count;
} Word;

void read_file(const char *filename, Word words[MAX_WORDS]);
int compare_words(const void *a, const void *b);
void print_results(Word words[MAX_WORDS]);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    Word words[MAX_WORDS];
    read_file(argv[1], words);

    qsort(words, sizeof(words) / sizeof(Word), sizeof(Word), compare_words);
    print_results(words);

    return 0;
}

void read_file(const char *filename, Word words[MAX_WORDS]) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_CHAR];
    char *token;

    int num_words = 0;
    while (fgets(line, sizeof(line), file)) {
        token = strtok(line, " ,.!?:;");

        while (token != NULL) {
            strcpy(words[num_words].word, token);
            words[num_words].count = 1;
            num_words++;

            if (num_words == MAX_WORDS) {
                printf("Warning: Max number of words reached\n");
                break;
            }

            token = strtok(NULL, " ,.!?:;");
        }
    }

    fclose(file);
}

int compare_words(const void *a, const void *b) {
    return strcmp(((Word *)a)->word, ((Word *)b)->word);
}

void print_results(Word words[MAX_WORDS]) {
    printf("\nWord\tCount\n");

    for (int i = 0; i < sizeof(words) / sizeof(Word); i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}