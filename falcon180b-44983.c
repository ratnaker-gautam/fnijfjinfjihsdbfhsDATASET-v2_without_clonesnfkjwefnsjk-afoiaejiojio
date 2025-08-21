//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_line(char* line, WordCount* word_counts) {
    char* word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        WordCount* wc = NULL;
        int found = 0;
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            if (word_counts[i].word[0] == '\0') {
                strcpy(word_counts[i].word, word);
                word_counts[i].count++;
                found = 1;
                break;
            }
            else if (strcmp(word_counts[i].word, word) == 0) {
                word_counts[i].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            for (i = 0; i < MAX_WORD_LENGTH; i++) {
                if (word_counts[i].word[0] == '\0') {
                    strcpy(word_counts[i].word, word);
                    word_counts[i].count++;
                    break;
                }
            }
        }
        word = strtok(NULL, ",.?!;:");
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORD_LENGTH];
    memset(word_counts, 0, sizeof(word_counts));
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        process_line(line, word_counts);
    }
    fclose(fp);
    printf("Word\tCount\n");
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
        }
    }
    return 0;
}