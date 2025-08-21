//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char *english;
    char *alien;
};

int main() {
    FILE *dict_file;
    struct word words[MAX_WORDS];
    int num_words = 0;
    char line[100];
    char *token;

    dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        printf("Error: Could not open dictionary file.\n");
        return 1;
    }

    while (fgets(line, 100, dict_file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Dictionary is full.\n");
                return 1;
            }
            words[num_words].english = strdup(token);
            words[num_words].alien = NULL;
            num_words++;
            token = strtok(NULL, " ");
        }
    }

    fclose(dict_file);

    printf("Enter English text to translate:\n");
    char english_text[10000];
    fgets(english_text, 10000, stdin);

    char *token_english = strtok(english_text, " ");
    while (token_english!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token_english, words[i].english) == 0) {
                printf("%s ", words[i].alien);
                break;
            }
        }
        if (i == num_words) {
            printf("Unknown word: %s ", token_english);
        }
        token_english = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}