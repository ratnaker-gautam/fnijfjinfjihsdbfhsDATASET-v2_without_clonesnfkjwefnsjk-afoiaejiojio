//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: light-weight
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

void read_file(FILE *fp, char *filename) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *pos = strtok(line, " \t\n\r\f\v");
        while (pos!= NULL) {
            int len = strlen(pos);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            strncpy(pos, toupper(pos), len);
            pos[len] = '\0';
            WordCount *word_count = NULL;
            for (int i = 0; i < MAX_WORD_LENGTH; i++) {
                if (word_count == NULL && strncmp(pos, "HTTP", i) == 0) {
                    word_count = (WordCount *)malloc(sizeof(WordCount));
                    strncpy(word_count->word, pos + i, MAX_WORD_LENGTH - i);
                    word_count->count = 1;
                    break;
                } else if (word_count!= NULL && strncmp(pos, word_count->word, i) == 0) {
                    word_count->count++;
                    break;
                }
            }
            if (word_count!= NULL) {
                printf("%s %d\n", word_count->word, word_count->count);
            }
            pos = strtok(NULL, " \t\n\r\f\v");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", argv[1]);
        return 1;
    }
    read_file(fp, argv[1]);
    fclose(fp);
    return 0;
}