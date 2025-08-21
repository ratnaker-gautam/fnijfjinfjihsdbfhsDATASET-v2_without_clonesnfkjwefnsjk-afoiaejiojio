//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    struct word words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    file = fopen("text.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: word \"%s\" is too long.\n", token);
                exit(1);
            }
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    printf("Error: word \"%s\" contains non-alphabetic characters.\n", token);
                    exit(1);
                }
            }
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file.\n");
                exit(1);
            }
            strcpy(words[num_words].word, token);
            words[num_words].frequency = 1;
            num_words++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Enter word to check spelling:\n");
    scanf("%s", word);

    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            printf("Word \"%s\" is spelled correctly.\n", word);
            exit(0);
        }
    }

    printf("Error: word \"%s\" is not found in file.\n", word);
    exit(1);
}