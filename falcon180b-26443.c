//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void word_count(char* text) {
    int i, j, k;
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];

    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }

    i = 0;
    while ((text[i]!= '\0') && (i < MAX_WORD_LENGTH)) {
        if (isalpha(text[i])) {
            j = 0;
            while ((isalpha(text[i])) && (j < MAX_WORD_LENGTH)) {
                word[j] = tolower(text[i]);
                i++;
                j++;
            }
            word[j] = '\0';

            k = 0;
            while ((k < MAX_WORDS) && (strcmp(word, words[k].word)!= 0)) {
                k++;
            }

            if (k == MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                exit(1);
            }

            strcpy(words[k].word, word);
            words[k].count++;
        } else {
            i++;
        }
    }

    printf("Word count:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char text[MAX_WORD_LENGTH];

    printf("Enter text: ");
    fgets(text, MAX_WORD_LENGTH, stdin);
    text[strcspn(text, "\n")] = '\0';

    word_count(text);

    return 0;
}