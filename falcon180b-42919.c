//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    struct word dictionary[MAX_WORDS];
    int i, j, k, numWords = 0;

    file = fopen("dictionary.txt", "r");

    if (file == NULL) {
        printf("Error: Dictionary file not found.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strcpy(word, "");
                for (j = i; j < strlen(line); j++) {
                    if (isalpha(line[j])) {
                        strcat(word, tolower(line[j]));
                    } else {
                        break;
                    }
                }
                if (strlen(word) > 0 && strcmp(word, "")!= 0) {
                    for (k = 0; k < numWords; k++) {
                        if (strcmp(word, dictionary[k].word) == 0) {
                            dictionary[k].count++;
                            break;
                        }
                    }
                    if (k == numWords) {
                        strcpy(dictionary[numWords].word, word);
                        dictionary[numWords].count = 1;
                        numWords++;
                    }
                }
            }
        }
    }

    fclose(file);

    printf("Enter a sentence to check spelling:\n");
    fgets(line, sizeof(line), stdin);

    for (i = 0; i < strlen(line); i++) {
        if (isalpha(line[i])) {
            strcpy(word, "");
            for (j = i; j < strlen(line); j++) {
                if (isalpha(line[j])) {
                    strcat(word, tolower(line[j]));
                } else {
                    break;
                }
            }
            if (strlen(word) > 0 && strcmp(word, "")!= 0) {
                for (k = 0; k < numWords; k++) {
                    if (strcmp(word, dictionary[k].word) == 0) {
                        printf("%s is spelled correctly.\n", word);
                        break;
                    }
                }
                if (k == numWords) {
                    printf("%s is spelled incorrectly.\n", word);
                }
            }
        }
    }

    return 0;
}