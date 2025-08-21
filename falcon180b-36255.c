//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

// Function to check if a word is in the dictionary
bool isInDictionary(char* word) {
    FILE* dictionary = fopen("dictionary.txt", "r");
    char line[100];
    while (fgets(line, sizeof(line), dictionary)!= NULL) {
        if (strcmp(line, word) == 0) {
            fclose(dictionary);
            return true;
        }
    }
    fclose(dictionary);
    return false;
}

// Function to suggest corrections for a misspelled word
void suggestCorrections(char* word) {
    char* corrected = calloc(strlen(word) + 1, sizeof(char));
    int j = 0;
    for (int i = 0; i < strlen(word); i++) {
        if (isalpha(word[i])) {
            corrected[j++] = tolower(word[i]);
        }
    }
    corrected[j] = '\0';

    FILE* dictionary = fopen("dictionary.txt", "r");
    char line[100];
    while (fgets(line, sizeof(line), dictionary)!= NULL) {
        int k = 0;
        for (int l = 0; l < strlen(line); l++) {
            if (isalpha(line[l])) {
                line[l] = tolower(line[l]);
            }
        }
        line[strlen(line)-1] = '\0';
        if (strcmp(corrected, line) == 0) {
            printf("%s\n", line);
        }
    }
    fclose(dictionary);
}

int main() {
    char sentence[1000];
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);

    char* token = strtok(sentence, ",.?!");
    while (token!= NULL) {
        if (strlen(token) > 2 &&!isalpha(token[0])) {
            suggestCorrections(token);
        } else if (!isInDictionary(token)) {
            printf("%s is not in the dictionary.\n", token);
        }
        token = strtok(NULL, ",.?!");
    }

    return 0;
}