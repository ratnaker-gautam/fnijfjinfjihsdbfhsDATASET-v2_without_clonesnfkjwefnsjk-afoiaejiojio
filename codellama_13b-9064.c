//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int main() {
    char text[MAX_WORDS][MAX_WORD_LEN];
    int text_len = 0;
    char word[MAX_WORD_LEN];
    int word_len = 0;
    int i, j, k;

    // Read text from stdin
    while (fgets(text[text_len], MAX_WORD_LEN, stdin)) {
        text_len++;
    }

    // Remove punctuation and convert to lowercase
    for (i = 0; i < text_len; i++) {
        for (j = 0; j < MAX_WORD_LEN; j++) {
            if (text[i][j] == '\n') {
                text[i][j] = '\0';
                break;
            }
            if (!isalpha(text[i][j])) {
                text[i][j] = ' ';
            } else {
                text[i][j] = tolower(text[i][j]);
            }
        }
    }

    // Count words
    for (i = 0; i < text_len; i++) {
        word_len = 0;
        for (j = 0; j < MAX_WORD_LEN; j++) {
            if (text[i][j] == '\0') {
                break;
            }
            if (text[i][j] == ' ') {
                if (word_len > 0) {
                    for (k = 0; k < MAX_WORDS; k++) {
                        if (strcmp(word, text[k]) == 0) {
                            break;
                        }
                    }
                    if (k == MAX_WORDS) {
                        strcpy(text[k], word);
                    }
                    word_len = 0;
                }
            } else {
                word[word_len] = text[i][j];
                word_len++;
            }
        }
    }

    // Print results
    for (i = 0; i < text_len; i++) {
        printf("%s\n", text[i]);
    }

    return 0;
}