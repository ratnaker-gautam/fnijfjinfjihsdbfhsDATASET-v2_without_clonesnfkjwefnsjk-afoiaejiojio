//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20
#define DICTIONARY_FILE "dictionary.txt"

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void readDictionary(Word *dictionary) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    int i = 0;

    file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            strcpy(dictionary[i].word, word);
            dictionary[i].count = 0;
            i++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void spellCheck(char *text, Word *dictionary, int *errorCount) {
    int i, j;
    char word[MAX_WORD_LENGTH];
    int found = 0;

    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            word[0] = tolower(text[i]);
            found = 0;
            for (j = 0; j < i; j++) {
                strcat(word, text[j]);
                found = 1;
            }
            if (found && strlen(word) > 1) {
                for (j = 0; j < MAX_WORDS; j++) {
                    if (strcmp(dictionary[j].word, word) == 0) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Possible spelling error: %s\n", word);
                    (*errorCount)++;
                }
            }
        }
    }
}

int main() {
    Word dictionary[MAX_WORDS];
    char text[MAX_WORD_LENGTH];
    int errorCount = 0;

    readDictionary(dictionary);

    printf("Enter text to check for spelling errors:\n");
    fgets(text, MAX_WORD_LENGTH, stdin);

    spellCheck(text, dictionary, &errorCount);

    printf("Total spelling errors found: %d\n", errorCount);

    return 0;
}