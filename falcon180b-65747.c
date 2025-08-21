//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} word_t;

word_t words[MAX_WORDS];
int num_words;

void load_dictionary() {
    FILE *dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        printf("Error: Unable to open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), dict_file)!= NULL) {
        int len = strlen(line);
        if (len >= MAX_WORD_LENGTH) {
            printf("Warning: Word '%s' is too long and will be ignored.\n", line);
            continue;
        }

        strcpy(words[num_words].word, line);
        words[num_words].is_correct = true;
        num_words++;
    }

    fclose(dict_file);
}

bool is_correct_word(const char *word) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        return false;
    }

    for (int i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            return words[i].is_correct;
        }
    }

    return false;
}

void suggest_corrections(const char *word) {
    int len = strlen(word);
    char *correct_word = malloc(len + 1);

    bool found_correct_word = false;
    for (int i = 0; i < num_words; i++) {
        int j;
        for (j = 0; j < len; j++) {
            if (tolower(word[j])!= tolower(words[i].word[j])) {
                break;
            }
        }

        if (j == len) {
            strcpy(correct_word, words[i].word);
            found_correct_word = true;
            break;
        }
    }

    if (!found_correct_word) {
        strcpy(correct_word, word);
    }

    printf("Did you mean: %s\n", correct_word);
    free(correct_word);
}

int main() {
    load_dictionary();

    char text[100000];
    printf("Enter text to check:\n");
    fgets(text, sizeof(text), stdin);

    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        if (is_correct_word(word)) {
            printf("%s\n", word);
        } else {
            suggest_corrections(word);
        }

        word = strtok(NULL, ",.?!;:");
    }

    return 0;
}