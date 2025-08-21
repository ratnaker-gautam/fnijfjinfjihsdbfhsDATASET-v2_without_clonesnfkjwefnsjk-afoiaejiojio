//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    
    return strcmp(wc1->word, wc2->word);
}

int main() {
    char input[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;
    
    printf("Enter the text to count words:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);
    
    i = 0;
    while (i < strlen(input)) {
        if (isspace(input[i])) {
            input[i] = '\0';
            words[numWords].word = strdup(word);
            words[numWords].count = 1;
            numWords++;
            memset(word, 0, MAX_WORD_LENGTH);
        } else {
            strncat(word, &input[i], 1);
        }
        i++;
    }
    
    if (strlen(word) > 0) {
        words[numWords].word = strdup(word);
        words[numWords].count = 1;
        numWords++;
    }
    
    qsort(words, numWords, sizeof(WordCount), compareWords);
    
    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
    
    for (i = 0; i < numWords; i++) {
        free(words[i].word);
    }
    
    return 0;
}