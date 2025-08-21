//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word*)a;
    Word *wordB = (Word*)b;
    
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LEN];
    int i, j, k;
    Word words[MAX_WORDS];
    
    file = fopen("spam.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }
    
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].count = 0;
    }
    
    while (fgets(line, sizeof(line), file)!= NULL) {
        j = 0;
        while ((k = strcspn(line, " \t\r\n\f\v,;:?!-"))!= 0) {
            if (j >= MAX_WORD_LEN) {
                printf("Error: Word is too long.\n");
                return 1;
            }
            line[k] = '\0';
            strcpy(word, line);
            tolower(word);
            for (k = 0; k < i; k++) {
                if (strcmp(word, words[k].word) == 0) {
                    words[k].count++;
                    break;
                }
            }
            if (k == i) {
                strcpy(words[i].word, word);
                words[i].count++;
                i++;
            }
            j++;
        }
    }
    
    qsort(words, MAX_WORDS, sizeof(Word), compareWords);
    
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
    
    return 0;
}