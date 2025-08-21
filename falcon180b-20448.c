//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 1000

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *word1 = (struct WordFrequency *)a;
    struct WordFrequency *word2 = (struct WordFrequency *)b;

    if(word1->frequency > word2->frequency) {
        return -1;
    } else if(word1->frequency < word2->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if(file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct WordFrequency wordFrequency[MAX_WORD_COUNT];
    int wordCount = 0;

    while(fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while(token!= NULL) {
            int i = 0;
            while(isalpha(token[i])) {
                word[i] = tolower(token[i]);
                i++;
            }
            word[i] = '\0';

            int found = 0;
            for(int j = 0; j < wordCount; j++) {
                if(strcmp(wordFrequency[j].word, word) == 0) {
                    wordFrequency[j].frequency++;
                    found = 1;
                    break;
                }
            }

            if(!found) {
                if(wordCount >= MAX_WORD_COUNT) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(wordFrequency[wordCount].word, word);
                wordFrequency[wordCount].frequency = 1;
                wordCount++;
            }

            token = strtok(NULL, ",.!?;:");
        }
    }

    qsort(wordFrequency, wordCount, sizeof(struct WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for(int i = 0; i < wordCount; i++) {
        printf("%s\t\t%d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }

    fclose(file);
    return 0;
}