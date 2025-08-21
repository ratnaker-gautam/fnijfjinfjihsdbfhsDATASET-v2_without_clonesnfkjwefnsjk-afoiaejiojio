//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void countWords(char *text, WordCount *wordCounts) {
    char *word = strtok(text, " \t\r\n\f\v,.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        if (strlen(word) > 0) {
            int j;
            for (j = 0; j < MAX_WORDS; j++) {
                if (strcmp(word, wordCounts[j].word) == 0) {
                    wordCounts[j].count++;
                    break;
                }
            }
            if (j == MAX_WORDS) {
                if (wordCounts->count == 0) {
                    strcpy(wordCounts->word, word);
                    wordCounts->count = 1;
                }
            }
        }
        word = strtok(NULL, " \t\r\n\f\v,.?!;:");
    }
}

int main() {
    char text[100000];
    WordCount wordCounts[MAX_WORDS];
    int i, j, maxCount = 0, maxIndex = 0;

    printf("Enter a block of text:\n");
    fgets(text, sizeof(text), stdin);

    countWords(text, wordCounts);

    printf("Word\tCount\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
            if (wordCounts[i].count > maxCount) {
                maxCount = wordCounts[i].count;
                maxIndex = i;
            }
        }
    }

    if (maxCount > 0) {
        printf("The most common word is '%s' with a count of %d.\n", wordCounts[maxIndex].word, maxCount);
    } else {
        printf("No common words found.\n");
    }

    return 0;
}