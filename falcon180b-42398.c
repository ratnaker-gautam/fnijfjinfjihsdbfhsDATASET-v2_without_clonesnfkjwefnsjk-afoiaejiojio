//Falcon-180B DATASET v1.0 Category: File handling ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(const char *filename, struct word_count *word_counts, int num_word_counts) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int num_words = 0;
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= num_word_counts) {
                break;
            }
            strncpy(word_counts[num_words].word, token, MAX_WORD_LENGTH);
            word_counts[num_words].word[MAX_WORD_LENGTH - 1] = '\0'; // ensure null termination
            word_counts[num_words].count = 1;
            num_words++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void write_word_counts(const struct word_count *word_counts, int num_word_counts, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < num_word_counts; i++) {
        fprintf(file, "%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(file);
}

int main() {
    const int NUM_WORD_COUNTS = 10;
    struct word_count word_counts[NUM_WORD_COUNTS];

    read_file("input.txt", word_counts, NUM_WORD_COUNTS);
    write_word_counts(word_counts, NUM_WORD_COUNTS, "output.txt");

    return 0;
}