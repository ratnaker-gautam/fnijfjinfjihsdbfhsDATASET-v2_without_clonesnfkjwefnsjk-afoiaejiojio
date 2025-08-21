//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char str[100];
    int i = 0;
    printf("Enter a string: ");
    fgets(str, 100, stdin);

    // Convert the string to lowercase
    for (i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }

    // Check for spelling errors
    int errors = 0;
    char word[20];
    for (i = 0; str[i] != '\0'; i++) {
        word[0] = str[i];
        word[1] = str[i + 1];
        word[2] = '\0';

        if (!isword(word)) {
            errors++;
        }
    }

    // Print the number of errors
    if (errors > 0) {
        printf("Number of spelling errors: %d\n", errors);
    } else {
        printf("No spelling errors found.\n");
    }

    return 0;
}

int isword(char *word) {
    // Define a list of valid words
    char *valid_words[] = {"the", "a", "of", "to", "in", "at", "for", "in", "that", "with", "by", "from", "about", "above", "below", "during", "before", "after", "with", "to"};

    // Check if the word is in the list
    for (int i = 0; valid_words[i] != NULL; i++) {
        if (strcmp(word, valid_words[i]) == 0) {
            return 1;
        }
    }

    return 0;
}