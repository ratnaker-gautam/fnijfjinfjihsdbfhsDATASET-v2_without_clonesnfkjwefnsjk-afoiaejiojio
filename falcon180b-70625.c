//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_in_dict;
} Word;

Word dictionary[MAX_WORDS];
int dict_size;

void load_dictionary() {
    FILE *dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        printf("Error loading dictionary.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, dict_file)!= NULL) {
        char *word = strtok(line, " \n");
        if (word == NULL)
            continue;
        strcpy(dictionary[dict_size].word, word);
        dictionary[dict_size].is_in_dict = true;
        dict_size++;
    }

    fclose(dict_file);
}

bool is_in_dict(char *word) {
    int i;
    for (i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i].word) == 0)
            return true;
    }
    return false;
}

void suggest_correction(char *word) {
    int i;
    for (i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i].word) == 0) {
            printf("%s\n", word);
            return;
        }
    }
    printf("Unknown word.\n");
}

int main() {
    load_dictionary();

    char text[MAX_WORD_LENGTH];
    while (fgets(text, MAX_WORD_LENGTH, stdin)!= NULL) {
        int i;
        char *word = strtok(text, ",.?!;:");
        while (word!= NULL) {
            if (is_in_dict(word)) {
                if (i == 0)
                    printf("%s\n", word);
                else
                    printf(", %s", word);
            } else {
                suggest_correction(word);
                printf(", %s", word);
            }
            i++;
            word = strtok(NULL, ",.?!;:");
        }
        printf("\n");
    }

    return 0;
}