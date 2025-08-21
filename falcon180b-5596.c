//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to split a line into words
void split_line(char* line, char** words) {
    int num_words = 0;
    char* word = strtok(line, " \t\r\n");
    while (word!= NULL) {
        words[num_words++] = word;
        word = strtok(NULL, " \t\r\n");
    }
}

// Function to count the frequency of each word
void count_words(char** words, int num_words, int* word_counts) {
    for (int i = 0; i < num_words; i++) {
        word_counts[hash(words[i]) % 100]++;
    }
}

// Function to hash a word
int hash(char* word) {
    int hash = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash = (hash * 31 + word[i]) % 100;
    }
    return hash;
}

// Function to print the word counts
void print_word_counts(int* word_counts) {
    for (int i = 0; i < 100; i++) {
        if (word_counts[i] > 0) {
            printf("%d: %d\n", i, word_counts[i]);
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE* log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char** words = malloc(100 * sizeof(char*));
    int num_words = 0;
    int word_counts[100] = {0};

    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        split_line(line, words);
        count_words(words, num_words, word_counts);
        num_words = 0;
    }

    if (num_words > 0) {
        count_words(words, num_words, word_counts);
    }

    print_word_counts(word_counts);

    free(words);
    fclose(log_file);

    return 0;
}