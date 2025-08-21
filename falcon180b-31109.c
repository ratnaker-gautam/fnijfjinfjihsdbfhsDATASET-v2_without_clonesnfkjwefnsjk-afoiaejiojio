//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int is_spam;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(char *word, int is_spam) {
    strcpy(words[num_words].word, word);
    words[num_words].is_spam = is_spam;
    num_words++;
}

int is_spam(char *text) {
    int i, j, k, len;
    int spam_count = 0;

    for (i = 0; i < num_words; i++) {
        len = strlen(words[i].word);
        for (j = 0; j <= strlen(text) - len; j++) {
            for (k = 0; k < len; k++) {
                if (tolower(text[j+k])!= tolower(words[i].word[k])) {
                    break;
                }
            }
            if (k == len) {
                spam_count++;
                break;
            }
        }
    }

    return (spam_count > 0);
}

int main() {
    char text[1000];

    printf("Enter some text to check for spam:\n");
    fgets(text, sizeof(text), stdin);

    if (is_spam(text)) {
        printf("This text is spam.\n");
    } else {
        printf("This text is not spam.\n");
    }

    return 0;
}