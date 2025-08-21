//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordFrequency freq[MAX_WORDS];
    int i, j, k, word_count = 0;

    for (i = 0; i < MAX_WORDS; i++) {
        freq[i].count = 0;
    }

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error: Input file not found.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            for (j = 0; j < strlen(token); j++) {
                if (isalpha(token[j])) {
                    word[k++] = tolower(token[j]);
                }
            }

            if (k > 0) {
                word[k] = '\0';
                for (j = 0; j < MAX_WORD_LENGTH; j++) {
                    if (strncmp(word, freq[j].word, strlen(freq[j].word)) == 0) {
                        freq[j].count++;
                        break;
                    }
                }

                if (j == MAX_WORD_LENGTH) {
                    for (j = 0; j < MAX_WORD_LENGTH; j++) {
                        if (freq[j].count == 0) {
                            strncpy(freq[j].word, word, strlen(word));
                            freq[j].count++;
                            break;
                        }
                    }
                }
            }

            k = 0;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Word\tFrequency\n");

    for (i = 0; i < MAX_WORDS; i++) {
        if (freq[i].count > 0) {
            printf("%s\t%d\n", freq[i].word, freq[i].count);
        }
    }

    return 0;
}