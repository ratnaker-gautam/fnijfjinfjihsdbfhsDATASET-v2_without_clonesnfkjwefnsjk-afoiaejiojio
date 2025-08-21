//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[100];
    int numWords = 0;
    int i;

    if(argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while(fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        numWords = 0;
        char *token = strtok(line, " \t\n\r\f\v,.?!;:");
        while(token!= NULL) {
            if(strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: word '%s' is too long\n", token);
                return 1;
            }
            strcpy(word, token);
            for(i = 0; i < strlen(word); i++) {
                if(!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            int found = 0;
            for(i = 0; i < numWords; i++) {
                if(strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if(!found) {
                if(numWords >= 100) {
                    printf("Error: too many unique words\n");
                    return 1;
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for(i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}