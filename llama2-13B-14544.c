//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 100
#define CHAR_COUNT 5

void process_text(char *text) {
    int i, j, k;
    char word[MAX_LENGTH];
    char *words[CHAR_COUNT];

    // Tokenize the text into individual words
    strtok(text, " ");
    words[0] = strtok(NULL, " ");
    words[1] = strtok(NULL, " ");
    words[2] = strtok(NULL, " ");
    words[3] = strtok(NULL, " ");
    words[4] = strtok(NULL, " ");

    // Shuffle the words
    for (i = 0; i < CHAR_COUNT; i++) {
        j = rand() % (i + 1);
        word[i] = words[j];
        words[j] = word[i];
    }

    // Reverse the words
    for (i = 0; i < CHAR_COUNT; i++) {
        word[i] = words[i];
    }

    // Print the shuffled and reversed text
    for (i = 0; i < CHAR_COUNT; i++) {
        printf("%s ", word[i]);
    }
    printf("\n");
}

int main() {
    char text[MAX_LENGTH];

    // Ask the user for text to process
    printf("Enter some text: ");
    fgets(text, MAX_LENGTH, stdin);

    // Process the text
    process_text(text);

    return 0;
}