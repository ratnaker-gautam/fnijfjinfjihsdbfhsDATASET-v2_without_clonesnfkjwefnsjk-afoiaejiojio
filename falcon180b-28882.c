//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 2048
#define MAX_WORD_LEN 64

// Count the number of words in a line
int count_words(char *line) {
    int count = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Count the number of lines in a file
int count_lines(FILE *file) {
    int count = 0;
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        count++;
    }
    return count;
}

// Print the frequency of each word in the log file
void print_word_frequency(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    int word_counts[MAX_WORD_LEN] = {0};
    int total_words = 0;

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        total_words += count_words(line);

        char *word = strtok(line, " ");
        while (word!= NULL) {
            int len = strlen(word);
            if (len >= MAX_WORD_LEN) {
                len = MAX_WORD_LEN - 1;
            }
            word_counts[len]++;
            word = strtok(NULL, " ");
        }
    }

    printf("Total words: %d\n", total_words);
    printf("Word length frequency:\n");
    for (int i = 1; i <= MAX_WORD_LEN; i++) {
        if (word_counts[i] > 0) {
            printf("%d: %d\n", i, word_counts[i]);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s logfile\n", argv[0]);
        exit(1);
    }

    print_word_frequency(argv[1]);

    return 0;
}