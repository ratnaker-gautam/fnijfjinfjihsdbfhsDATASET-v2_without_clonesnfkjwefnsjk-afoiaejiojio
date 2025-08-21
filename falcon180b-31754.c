//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

struct word {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
};

struct dictionary {
    struct word words[MAX_DICTIONARY_SIZE];
    int num_words;
};

void load_dictionary(struct dictionary *dict) {
    FILE *file = fopen("dictionary.txt", "r");

    if (file == NULL) {
        printf("Error loading dictionary\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        if (line[i] == '\0') {
            continue;
        }
        struct word *word = &dict->words[dict->num_words];
        strcpy(word->word, line);
        word->is_correct = true;
        dict->num_words++;
    }

    fclose(file);
}

bool is_correct_word(struct dictionary *dict, char *word) {
    int i = 0;
    while (dict->words[i].is_correct && strcmp(dict->words[i].word, word)!= 0) {
        i++;
    }
    return dict->words[i].is_correct;
}

void spell_check(struct dictionary *dict, FILE *file) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        if (line[i] == '\0') {
            continue;
        }
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (!is_correct_word(dict, word)) {
                printf("Possible spelling error: %s\n", word);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

int main() {
    struct dictionary dict;
    load_dictionary(&dict);

    FILE *file = fopen("document.txt", "r");

    if (file == NULL) {
        printf("Error opening document\n");
        exit(1);
    }

    spell_check(&dict, file);

    fclose(file);
    return 0;
}