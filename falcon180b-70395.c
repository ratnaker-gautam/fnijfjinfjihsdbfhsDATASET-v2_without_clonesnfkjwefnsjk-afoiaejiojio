//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 8192
#define MAX_WORD_SIZE 256

// Function to split a line into words
void split_line(char* line, char** words) {
    char* word = strtok(line, " ");
    int count = 0;
    while (word!= NULL) {
        words[count++] = word;
        word = strtok(NULL, " ");
    }
}

// Function to count the frequency of each word
void count_words(char** words, int num_words, int* freq) {
    for (int i = 0; i < num_words; i++) {
        int index = strlen(words[i]) - 1;
        while (index >= 0 && words[i][index] == '.') {
            index--;
        }
        freq[i] = 1;
        for (int j = 0; j < i; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                freq[i] += freq[j];
            }
        }
    }
}

// Function to print the word frequency table
void print_freq_table(char** words, int num_words, int* freq) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i], freq[i]);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_SIZE];
    char* words[MAX_WORD_SIZE];
    int num_words = 0;
    int freq[MAX_WORD_SIZE];

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        num_words = 0;
        split_line(line, words);
        count_words(words, num_words, freq);
        print_freq_table(words, num_words, freq);
        num_words = 0;
    }

    fclose(file);
    return 0;
}