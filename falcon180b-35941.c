//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    char input[1000];
    char *token;
    int i = 0;
    WordCount words[MAX_WORDS];

    printf("Enter a block of text:\n");
    fgets(input, sizeof(input), stdin);

    // Remove trailing newline
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input
    token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        if (i >= MAX_WORDS) {
            printf("Error: Maximum number of words exceeded.\n");
            exit(1);
        }

        strcpy(words[i].word, token);
        words[i].count = 0;
        i++;

        token = strtok(NULL, ",.?!;:");
    }

    // Count word occurrences
    for (i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            for (int j = 0; j < i; j++) {
                if (isalpha(input[j])) {
                    strncat(words[0].word, &input[j], 1);
                }
            }

            int wordLen = strlen(words[0].word);
            for (int j = 0; j < MAX_WORDS; j++) {
                if (strcmp(words[j].word, words[0].word) == 0) {
                    words[j].count++;
                    break;
                }
            }
        }
    }

    // Sort words by count
    qsort(words, i, sizeof(WordCount), compareWords);

    // Print results
    for (int j = 0; j < i; j++) {
        printf("%s: %d\n", words[j].word, words[j].count);
    }

    return 0;
}