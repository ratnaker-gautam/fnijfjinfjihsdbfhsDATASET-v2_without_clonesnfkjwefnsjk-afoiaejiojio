//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *fp;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Open input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    // Read input file and count words
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *ptr = strtok(line, " \t\n\r\f\v");
        while (ptr!= NULL) {
            strcpy(word, ptr);
            int len = strlen(word);
            if (len > 0 && isalpha(word[0])) {
                for (i = 0; i < num_words; i++) {
                    if (strcmp(word, words[i].word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    strcpy(words[num_words].word, word);
                    words[num_words].count = 1;
                    num_words++;
                }
            }
            ptr = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Sort words by frequency
    for (i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                Word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequencies
    for (i = 0; i < num_words; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(fp);
    return 0;
}