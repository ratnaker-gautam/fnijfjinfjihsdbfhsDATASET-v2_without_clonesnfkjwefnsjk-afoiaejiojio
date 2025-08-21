//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct word {
    char *english;
    char *alien;
};

int main() {
    struct word words[MAX_WORDS];
    int num_words = 0;
    char english_word[MAX_WORD_LEN];
    char alien_word[MAX_WORD_LEN];
    FILE *dict_file;
    char line[MAX_WORD_LEN];

    // Open dictionary file
    dict_file = fopen("dictionary.txt", "r");
    if (dict_file == NULL) {
        printf("Error opening dictionary file.\n");
        exit(1);
    }

    // Read words from dictionary file
    while (fgets(line, MAX_WORD_LEN, dict_file)!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Dictionary too large.\n");
            exit(1);
        }
        words[num_words].english = strdup(line);
        words[num_words].alien = NULL;
        num_words++;
    }
    fclose(dict_file);

    // Translate English to Alien
    printf("Enter English words to translate:\n");
    while (fgets(english_word, MAX_WORD_LEN, stdin)!= NULL) {
        english_word[strcspn(english_word, "\n")] = '\0'; // Remove newline character
        for (int i = 0; i < num_words; i++) {
            if (strcmp(english_word, words[i].english) == 0) {
                printf("%s -> %s\n", english_word, words[i].alien);
                break;
            }
        }
    }

    return 0;
}