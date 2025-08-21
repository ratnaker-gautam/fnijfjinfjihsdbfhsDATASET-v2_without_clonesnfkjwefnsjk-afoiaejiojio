//Falcon-180B DATASET v1.0 Category: Database querying ; Style: active
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    char input[MAX_WORD_LENGTH];
    char delimiter[] = ",.?!;:";
    int numWords = 0;
    WordCount words[MAX_WORDS];
    int i, j;

    // Prompt the user for input
    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Count the number of words
    for (i = 0; input[i]!= '\0'; i++) {
        if (strchr(delimiter, input[i])!= NULL) {
            numWords++;
        }
    }

    // Initialize the word count array
    for (i = 0; i < numWords; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }

    // Parse the input string and count the occurrences of each word
    i = 0;
    while (input[i]!= '\0') {
        if (isalpha(input[i])) {
            j = i;
            while (isalpha(input[j]) && j < MAX_WORD_LENGTH) {
                input[j] = tolower(input[j]);
                j++;
            }
            strncpy(words[numWords - 1].word, input + i, j - i);
            words[numWords - 1].count++;
        } else if (strchr(delimiter, input[i])!= NULL) {
            j = i;
            while (strchr(delimiter, input[j]) == NULL && j < MAX_WORD_LENGTH) {
                j++;
            }
            strncpy(words[numWords - 1].word, input + i, j - i);
            words[numWords - 1].count++;
        }
        i = j;
    }

    // Print the word count results
    for (i = 0; i < numWords; i++) {
        if (strlen(words[i].word) == 0) {
            continue;
        }
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}