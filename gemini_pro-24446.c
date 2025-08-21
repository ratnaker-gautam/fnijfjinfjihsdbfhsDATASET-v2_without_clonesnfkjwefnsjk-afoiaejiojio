//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    int i;

    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    if (num_words < MAX_WORDS) {
        strcpy(words[num_words].word, word);
        words[num_words].count = 1;
        num_words++;
    }
}

int is_spam(char *text) {
    int i, j;
    int spam_score = 0;

    char *token = strtok(text, " ");
    while (token != NULL) {
        for (i = 0; i < num_words; i++) {
            if (strcmp(words[i].word, token) == 0) {
                spam_score += words[i].count;
            }
        }

        token = strtok(NULL, " ");
    }

    if (spam_score > 100) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char *text = "This is a test of the spam detection system. This is a test of the spam detection system. This is a test of the spam detection system.";
    int result;

    add_word("this");
    add_word("is");
    add_word("a");
    add_word("test");
    add_word("of");
    add_word("the");
    add_word("spam");
    add_word("detection");
    add_word("system");

    result = is_spam(text);

    if (result) {
        printf("The text is spam.\n");
    } else {
        printf("The text is not spam.\n");
    }

    return 0;
}