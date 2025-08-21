//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

// Function to remove leading and trailing whitespaces from a string
void trim_whitespaces(char *str) {
    int start = 0, end = 0;
    while(isspace((unsigned char)str[start])) {
        start++;
    }
    end = strlen(str) - 1;
    while(isspace((unsigned char)str[end]) && str[end] != '\0') {
        str[end--] = '\0';
    }
    if(start > end) {
        str[0] = '\0';
    } else {
        memmove(str, str + start, strlen(str + start) + 1);
    }
}

// Structure to store word and its frequency
typedef struct Word {
    char word[WORD_LENGTH];
    int freq;
} Word;

// Function to compare two words for qsort
int compare_words(const void *a, const void *b) {
    return strcmp(((Word *)a)->word, ((Word *)b)->word);
}

// Function to read words from input file
void read_words_from_file(char *filename, Word words[]) {
    FILE *file = fopen(filename, "r");
    char line[1024];
    int index = 0;

    if(file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while(fgets(line, sizeof(line), file) != NULL) {
        char *token = strtok(line, " \t\n\r,");
        while(token != NULL) {
            trim_whitespaces(token);
            strcpy(words[index].word, token);
            words[index].freq++;
            index++;
            if(index >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                exit(EXIT_FAILURE);
            }
            token = strtok(NULL, " \t\n\r,");
        }
    }

    fclose(file);

    qsort(words, index, sizeof(Word), compare_words);
}

// Function to display the results
void display_results(Word words[], int num_words) {
    int i;

    printf("\nWord frequencies:\n");
    for(i = 0; i < num_words; i++) {
        printf("%s : %d\n", words[i].word, words[i].freq);
    }
}

int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Word words[MAX_WORDS];
    int num_words = 0;

    read_words_from_file(argv[1], words);
    display_results(words, num_words);

    return EXIT_SUCCESS;
}