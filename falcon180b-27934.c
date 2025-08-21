//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    char input[MAX_WORDS][MAX_WORD_LEN];
    int numWords = 0;
    int i, j, k;
    char delimiters[] = ",.?!;:\"'()[]{}<>";

    printf("Enter some text: ");
    fgets(input[numWords], MAX_WORD_LEN, stdin);
    input[numWords][strcspn(input[numWords], "\n")] = '\0';
    numWords++;

    for (i = 0; i < numWords; i++) {
        for (j = 0; j < strlen(input[i]); j++) {
            if (isalpha(input[i][j])) {
                input[i][j] = tolower(input[i][j]);
            } else {
                input[i][j] = '\0';
            }
        }
    }

    WordCount words[MAX_WORDS];
    for (i = 0; i < numWords; i++) {
        if (strcmp(input[i], "")!= 0) {
            for (j = 0; j < strlen(input[i]); j++) {
                if (input[i][j]!= '\0') {
                    if (j == 0) {
                        k = 0;
                    } else {
                        k = 1;
                    }
                    while (strchr(delimiters, input[i][j])!= NULL) {
                        if (j == strlen(input[i]) - 1) {
                            if (k == 0) {
                                words[numWords].word = malloc(j + 1);
                                strncpy(words[numWords].word, input[i], j);
                                words[numWords].word[j] = '\0';
                                words[numWords].count = 1;
                                numWords++;
                            } else {
                                words[k - 1].count++;
                            }
                            break;
                        } else {
                            j++;
                        }
                    }
                }
            }
        }
    }

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}