//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    return strcmp(((WordCount *)a)->word, ((WordCount *)b)->word);
}

void add_word(WordCount words[], int *num_words, const char *word) {
    for (int i = 0; i < *num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    strcpy(words[*num_words].word, word);
    words[*num_words].count = 1;
    (*num_words)++;
}

void print_word_counts(WordCount words[], int num_words) {
    qsort(words, num_words, sizeof(WordCount), compare);
    
    printf("%-20s | Count\n", "Word");
    printf("-----------------------\n");
    for (int i = 0; i < num_words; i++) {
        printf("%-20s | %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    WordCount words[MAX_WORDS];
    int num_words = 0;
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        char *token = strtok(buffer, " \n\t.,;:!?\"()[]{}<>");
        while (token != NULL) {
            add_word(words, &num_words, token);
            token = strtok(NULL, " \n\t.,;:!?\"()[]{}<>");
        }
    }

    fclose(file);
    
    print_word_counts(words, num_words);

    return 0;
}