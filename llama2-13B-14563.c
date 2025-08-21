//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define WORD_COUNT_MAX 100

struct word {
    char *word;
    int count;
};

int main() {
    struct word words[WORD_COUNT_MAX];
    int i, j, word_count = 0;
    char line[1024];

    // Retro-style splash screen
    printf("Welcome to the C Word Count Tool! \n");
    printf("Version 1.0.0\n");
    printf("Copyright (c) 1995-2023 by Your Name\n");
    printf("All rights reserved.\n");
    printf("Please enter a file name: ");

    // Read the file
    while (fgets(line, 1024, stdin) != NULL) {
        // Tokenize the line
        for (i = 0; line[i] != '\0'; i++) {
            if (isspace(line[i])) {
                continue;
            }
            words[word_count].word = line + i;
            words[word_count].count = 1;
            word_count++;
            if (word_count >= WORD_COUNT_MAX) {
                break;
            }
        }
    }

    // Print the word count
    printf("Word Count: %d\n", word_count);

    // Print the word list
    for (i = 0; i < word_count; i++) {
        printf("%d. %s (%d times)\n", i + 1, words[i].word, words[i].count);
    }

    // Retro-style exit screen
    printf("Thank you for using the C Word Count Tool! \n");
    printf("Please press a key to continue...\n");
    getchar();
    return 0;
}