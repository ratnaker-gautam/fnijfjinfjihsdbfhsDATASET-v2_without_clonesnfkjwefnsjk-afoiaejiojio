//Falcon-180B DATASET v1.0 Category: Memory management ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000

// Function to allocate memory dynamically
void *my_malloc(size_t size) {
    void *ptr;
    ptr = malloc(size);
    if (ptr == NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(1);
    }
    return ptr;
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *words[MAX_NUM_WORDS];
    int num_words = 0;
    char *ptr;
    FILE *fp;

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Input file not found!\n");
        exit(1);
    }

    // Read input file line by line
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Convert line to lowercase
        for (ptr = line; *ptr!= '\0'; ptr++) {
            *ptr = tolower(*ptr);
        }

        // Tokenize line into words
        char *token = strtok(line, " \t\n");
        while (token!= NULL && num_words < MAX_NUM_WORDS) {
            // Allocate memory dynamically for each word
            words[num_words] = my_malloc(MAX_WORD_LENGTH);
            strcpy(words[num_words], token);
            num_words++;

            // Get next token
            token = strtok(NULL, " \t\n");
        }
    }

    // Close input file
    fclose(fp);

    // Print words
    printf("Words:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }

    // Free memory dynamically
    for (int i = 0; i < num_words; i++) {
        free(words[i]);
    }

    return 0;
}