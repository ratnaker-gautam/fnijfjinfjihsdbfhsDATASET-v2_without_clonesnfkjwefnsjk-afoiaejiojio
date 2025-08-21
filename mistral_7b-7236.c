//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define NUM_ALIEN_WORDS 10

typedef struct {
    char *alien_word;
    char *earth_word;
} alien_word;

alien_word words[NUM_ALIEN_WORDS] = {
    {"glxrk", "murder"},
    {"zrxqz", "theft"},
    {"vg'z", "poison"},
    {"qzxhx", "thief"},
    {"frr", "suspect"},
    {"skrk", "weapon"},
    {"xqxq", "lie"},
    {"grg", "truth"},
    {"vgtz", "suspects"},
    {"zg'v", "arrest"}
};

void translate_alien_word(char *alien_word) {
    int i;
    for (i = 0; i < NUM_ALIEN_WORDS; i++) {
        if (strcmp(words[i].alien_word, alien_word) == 0) {
            printf("%s\n", words[i].earth_word);
            return;
        }
    }

    printf("Unknown alien word: %s\n", alien_word);
}

int main() {
    char input[MAX_WORD_LEN];
    char *token;
    char *separator = " ";

    printf("Professor: Dr. Watson, I believe the aliens have communicated a message to us. Kindly translate the following alien words into English:\n");

    while (fgets(input, sizeof(input), stdin) != NULL) {
        token = strtok(input, separator);
        while (token != NULL) {
            for (int i = 0; i < MAX_WORD_LEN; i++) {
                if (isalpha(token[i])) {
                    token[i] = tolower(token[i]);
                }
            }

            translate_alien_word(token);
            token = strtok(NULL, separator);
        }
    }

    return 0;
}