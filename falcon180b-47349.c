//Falcon-180B DATASET v1.0 Category: Educational ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

int main() {
    char input_string[MAX_WORD_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words = 0;

    printf("Enter a string: ");
    fgets(input_string, MAX_WORD_LENGTH, stdin);

    // Remove newline character from input string
    int i = strlen(input_string) - 1;
    while (i >= 0 && input_string[i] == '\n') {
        input_string[i] = '\0';
        i--;
    }

    // Split input string into words
    char *token = strtok(input_string, " ");
    while (token!= NULL && num_words < MAX_WORDS) {
        strcpy(words[num_words], token);
        num_words++;
        token = strtok(NULL, " ");
    }

    // Sort words alphabetically
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                char temp[MAX_WORD_LENGTH];
                strcpy(temp, words[i]);
                strcpy(words[i], words[j]);
                strcpy(words[j], temp);
            }
        }
    }

    // Print sorted words
    printf("Sorted words:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }

    return 0;
}