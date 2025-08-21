//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_WORDS 5000

typedef struct {
    char word[MAX_SIZE];
    int frequency;
} WordFrequency;

int compare(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input[MAX_SIZE];
    char* words[MAX_WORDS];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    printf("Enter text:\n");
    fgets(input, MAX_SIZE, stdin);

    char* token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, words[i]) == 0) {
                wordFrequencies[i].frequency++;
                break;
            }
        }
        if (i == numWords) {
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }
            words[numWords] = strdup(token);
            wordFrequencies[numWords].frequency = 1;
            numWords++;
        }
        token = strtok(NULL, ",.?!;:");
    }

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compare);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i], wordFrequencies[i].frequency);
    }

    return 0;
}