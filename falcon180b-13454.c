//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;

    if (word1->frequency > word2->frequency) {
        return -1;
    } else if (word1->frequency < word2->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int i;
    WordFrequency words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    memset(words, 0, sizeof(WordFrequency) * MAX_WORDS);

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline character

        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                word[0] = tolower(line[i]);
                wordLength = 1;

                while (i < strlen(line) && isalpha(line[i])) {
                    strncat(word, &line[i], 1);
                    i++;
                    wordLength++;
                }

                if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                    for (i = 0; i < MAX_WORDS; i++) {
                        if (strcmp(words[i].word, word) == 0) {
                            words[i].frequency++;
                            break;
                        }
                    }

                    if (i == MAX_WORDS) {
                        for (i = 0; i < MAX_WORDS; i++) {
                            if (strcmp(words[i].word, "") == 0) {
                                strcpy(words[i].word, word);
                                words[i].frequency = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    fclose(inputFile);

    qsort(words, MAX_WORDS, sizeof(WordFrequency), compareWords);

    printf("Word\t\tFrequency\n");
    for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}