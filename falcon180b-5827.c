//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 50
#define MAX_SENTENCE_SIZE 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    
    return strcmp(wc1->word, wc2->word);
}

int main() {
    char sentence[MAX_SENTENCE_SIZE];
    char word[MAX_WORD_SIZE];
    WordCount words[100];
    int numWords = 0;
    int i, j;
    
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_SIZE, stdin);
    
    // Remove newline character from end of sentence
    sentence[strcspn(sentence, "\n")] = '\0';
    
    // Convert sentence to lowercase
    for (i = 0; sentence[i]!= '\0'; i++) {
        sentence[i] = tolower(sentence[i]);
    }
    
    // Tokenize sentence into words
    char *token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        strncpy(word, token, MAX_WORD_SIZE);
        word[MAX_WORD_SIZE - 1] = '\0';
        
        // Check if word is already in array
        for (j = 0; j < numWords; j++) {
            if (strcmp(word, words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }
        
        // If word is not in array, add it
        if (j == numWords) {
            strncpy(words[numWords].word, word, MAX_WORD_SIZE);
            words[numWords].word[MAX_WORD_SIZE - 1] = '\0';
            words[numWords].count = 1;
            numWords++;
        }
        
        token = strtok(NULL, ",.?!;:");
    }
    
    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);
    
    // Print results
    printf("Word frequencies:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    
    return 0;
}