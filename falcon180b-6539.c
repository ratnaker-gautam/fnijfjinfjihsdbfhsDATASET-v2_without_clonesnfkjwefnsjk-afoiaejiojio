//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: satisfied
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
};

void load_dictionary(struct word dictionary[MAX_WORDS]) {
    // Load dictionary from file or hardcode it here
    strcpy(dictionary[0].word, "correct");
    dictionary[0].is_correct = true;

    strcpy(dictionary[1].word, "incorrect");
    dictionary[1].is_correct = false;

    // Add more words as needed
}

int main() {
    FILE *file;
    char filename[50];
    char line[100];
    struct word dictionary[MAX_WORDS];
    load_dictionary(dictionary);

    printf("Enter filename: ");
    scanf("%s", filename);

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int i, j;
        char word[MAX_WORD_LENGTH];
        bool is_correct = true;

        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strcat(word, tolower(line[i]));
            } else if (word[0]!= '\0') {
                is_correct = false;
                break;
            }
        }

        if (word[0]!= '\0') {
            for (j = 0; j < MAX_WORDS; j++) {
                if (strcmp(dictionary[j].word, word) == 0) {
                    is_correct = dictionary[j].is_correct;
                    break;
                }
            }

            if (!is_correct) {
                printf("Possible spelling error: %s\n", word);
            }
        }
    }

    fclose(file);

    return 0;
}