//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

void load_words(char **words, int *num_words) {
    // Load words from a file or hard-coded list
    char line[MAX_WORD_LENGTH];
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open words.txt\n");
        exit(1);
    }
    int i = 0;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f");
        while (word!= NULL) {
            words[i] = strdup(word);
            word = strtok(NULL, " \t\n\r\f");
            i++;
        }
    }
    fclose(file);
    *num_words = i;
}

void free_words(char **words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        free(words[i]);
    }
    free(words);
}

void spell_check(char *text, Word *words, int num_words) {
    int len = strlen(text);
    int i = 0;
    while (i < len) {
        char word[MAX_WORD_LENGTH];
        int j = i;
        while (j < len && isalnum(text[j])) {
            word[j - i] = tolower(text[j]);
            j++;
        }
        word[j - i] = '\0';
        i += strlen(word);
        bool is_correct = true;
        for (int k = 0; k < num_words; k++) {
            if (strcmp(word, words[k].word) == 0) {
                words[k].is_correct = true;
                break;
            }
        }
        if (!is_correct) {
            printf("Possible spelling mistake: %s\n", word);
        }
    }
}

int main() {
    char *text = "The quick brown fox jumps over the lazy dog. The dog wakes up and chases the fox. The fox runs away.";
    char **words;
    int num_words;
    load_words(words, &num_words);
    spell_check(text, words, num_words);
    free_words(words, num_words);
    return 0;
}