//Falcon-180B DATASET v1.0 Category: Text processing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

int main() {
    char input_text[10000];
    char *words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    // Read text input from user
    printf("Enter some text: ");
    fgets(input_text, sizeof(input_text), stdin);

    // Convert text to lowercase
    for (i = 0; input_text[i]!= '\0'; i++) {
        input_text[i] = tolower(input_text[i]);
    }

    // Tokenize text into words
    char *word = strtok(input_text, " \t\n\r\f\v");
    while (word!= NULL && num_words < MAX_WORDS) {
        words[num_words++] = word;
        word = strtok(NULL, " \t\n\r\f\v");
    }

    // Sort words alphabetically
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                char *temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print sorted words
    printf("Sorted words:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    return 0;
}