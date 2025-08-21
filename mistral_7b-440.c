//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_LEN 50

typedef struct {
    char word[MAX_LEN];
    int count;
} Word;

void process_text(char *text) {
    Word words[MAX_WORDS];
    int num_words = 0;
    char word[MAX_LEN];

    while (*text != '\0') {
        if (isspace(*text)) {
            if (num_words > 0) {
                strcpy(words[num_words - 1].word, word);
                words[num_words - 1].count++;
                num_words--;
                memset(word, 0, MAX_LEN);
            }
        } else {
            int i = 0;
            while (isalnum(text[i])) {
                word[i] = tolower(text[i]);
                i++;
            }
            word[i] = '\0';

            if (num_words < MAX_WORDS) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
        }

        text++;
    }

    if (num_words > 0) {
        strcpy(words[num_words - 1].word, word);
        words[num_words - 1].count++;
    }

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";
    process_text(text);

    return 0;
}