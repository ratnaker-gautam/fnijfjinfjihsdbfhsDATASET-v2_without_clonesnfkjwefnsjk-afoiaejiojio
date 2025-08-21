//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: high level of detail
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Function to check if a word is spelled correctly
int isWordSpelledCorrectly(char *word) {
    // Check if the word is empty or NULL
    if (word == NULL || strlen(word) == 0) {
        return 0;
    }

    // Convert the word to lowercase
    for (int i = 0; i < strlen(word); i++) {
        word[i] = tolower(word[i]);
    }

    // Check if the word is in the dictionary
    char *dictionary[] = {
        "apple",
        "banana",
        "cherry",
        "date",
        "fig",
        "grape",
        "kiwi",
        "lemon",
        "mango",
        "nectarine",
        "orange",
        "peach",
        "plum",
        "quince",
        "raspberry",
        "strawberry",
        "watermelon",
    };

    int numWords = sizeof(dictionary) / sizeof(dictionary[0]);

    for (int i = 0; i < numWords; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char word[100];

    printf("Enter a word: ");
    fgets(word, sizeof(word), stdin);

    // Remove the newline character from the input
    word[strcspn(word, "\n")] = '\0';

    if (isWordSpelledCorrectly(word)) {
        printf("%s is spelled correctly!\n", word);
    } else {
        printf("%s is not spelled correctly.\n", word);
    }

    return 0;
}