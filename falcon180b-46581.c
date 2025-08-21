//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    FILE *fp;
    char line[1000], word[MAX_WORD_LENGTH];
    int i, j, k, wordCount = 0;
    WordFrequency words[MAX_WORDS];
    
    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    
    while (fgets(line, sizeof(line), fp)!= NULL) {
        i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i]) && j < MAX_WORD_LENGTH - 1) {
                    word[j++] = tolower(line[i++]);
                }
                word[j] = '\0';
                
                for (k = 0; k < wordCount; k++) {
                    if (strcmp(word, words[k].word) == 0) {
                        words[k].frequency++;
                        break;
                    }
                }
                
                if (k == wordCount) {
                    strcpy(words[wordCount].word, word);
                    words[wordCount].frequency = 1;
                    wordCount++;
                }
            }
            i++;
        }
    }
    
    printf("Word\tFrequency\n");
    for (i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }
    
    fclose(fp);
    return 0;
}