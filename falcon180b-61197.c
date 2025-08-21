//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 30

struct word {
    char word[MAX_WORD_LEN];
    int count;
};

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LEN];
    int i, j, k;
    struct word dict[MAX_WORDS];

    // Initialize dictionary
    for (i = 0; i < MAX_WORDS; i++) {
        dict[i].word[0] = '\0';
        dict[i].count = 0;
    }

    // Read dictionary file
    file = fopen("dictionary.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open dictionary file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:-_\"'");
        while (token!= NULL) {
            strcpy(word, token);
            // Convert to lowercase
            for (j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }
            // Check if word is already in dictionary
            for (k = 0; k < i; k++) {
                if (strcmp(word, dict[k].word) == 0) {
                    dict[k].count++;
                    break;
                }
            }
            // Add new word to dictionary
            if (k == i) {
                strcpy(dict[i].word, word);
                dict[i].count = 1;
                i++;
            }
            token = strtok(NULL, ",.?!;:-_\"'");
        }
    }
    fclose(file);

    // Read input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:-_\"'");
        while (token!= NULL) {
            strcpy(word, token);
            // Convert to lowercase
            for (j = 0; j < strlen(word); j++) {
                word[j] = tolower(word[j]);
            }
            // Check if word is in dictionary
            for (k = 0; k < i; k++) {
                if (strcmp(word, dict[k].word) == 0) {
                    printf("%s ", word);
                    break;
                }
            }
            // Word not found in dictionary
            if (k == i) {
                printf("%s ", word);
            }
            token = strtok(NULL, ",.?!;:-_\"'");
        }
        printf("\n");
    }

    fclose(file);
    return 0;
}