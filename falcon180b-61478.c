//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

void read_file(FILE *file, char *buffer, int length) {
    int chars_read = fread(buffer, sizeof(char), length, file);
    if (ferror(file)) {
        printf("Error reading file.\n");
        exit(1);
    }
    buffer[chars_read - 1] = '\0';
}

void process_line(char *line, WordFrequency *word_frequencies, int num_words) {
    char *token = strtok(line, " ");
    while (token!= NULL && num_words > 0) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, word_frequencies[i].word) == 0) {
                word_frequencies[i].frequency++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Max number of words reached.\n");
                exit(1);
            }
            word_frequencies[num_words].word = strdup(token);
            word_frequencies[num_words].frequency = 1;
            num_words++;
        }
        token = strtok(NULL, " ");
    }
}

void print_word_frequencies(WordFrequency *word_frequencies, int num_words) {
    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char buffer[MAX_LINE_LENGTH];
    WordFrequency word_frequencies[MAX_NUM_WORDS];
    int num_words = 0;

    while (fgets(buffer, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(buffer, word_frequencies, num_words);
    }

    fclose(file);
    print_word_frequencies(word_frequencies, num_words);

    return 0;
}