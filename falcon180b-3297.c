//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compare(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH] = { 0 };
    int wordCount = 0;
    int totalWords = 0;
    WordFrequency words[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            strcat(word, ch);
        } else {
            if (strlen(word) > 0) {
                totalWords++;
                wordCount = 0;
                for (int i = 0; i < wordCount; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].frequency++;
                        break;
                    }
                }
                if (wordCount == MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                } else {
                    strcpy(words[wordCount].word, word);
                    words[wordCount].frequency = 1;
                    wordCount++;
                }
            }
            word[0] = '\0';
        }
    }

    fclose(file);

    qsort(words, totalWords, sizeof(WordFrequency), compare);

    printf("Word\tFrequency\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}