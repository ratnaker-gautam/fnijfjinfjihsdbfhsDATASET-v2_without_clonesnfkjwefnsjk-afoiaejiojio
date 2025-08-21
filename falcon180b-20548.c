//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *word1 = a;
    const WordCount *word2 = b;
    
    return strcmp(word1->word, word2->word);
}

int main() {
    char input_string[100000]; // maximum input string length
    char *token;
    WordCount word_counts[MAX_WORD_COUNT];
    int num_words = 0;
    
    printf("Enter a string: ");
    fgets(input_string, sizeof(input_string), stdin);
    
    // remove newline character from input string
    input_string[strcspn(input_string, "\n")] = '\0';
    
    // split input string into words
    token = strtok(input_string, " \t\r\n\f\v");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word_counts[i].word, token) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words >= MAX_WORD_COUNT) {
                printf("Error: maximum word count exceeded.\n");
                exit(1);
            }
            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count = 1;
            num_words++;
        }
        token = strtok(NULL, " \t\r\n\f\v");
    }
    
    // sort words by frequency
    qsort(word_counts, num_words, sizeof(WordCount), compare_words);
    
    // print word counts
    printf("Word counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
    
    return 0;
}