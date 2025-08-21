//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 2048
#define MAX_WORD_LEN 64

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void process_line(char* line, WordCount* word_counts) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LEN && word_counts[i].word[0]!= '\0'; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == MAX_WORD_LEN) {
            strncpy(word_counts[i].word, word, MAX_WORD_LEN - 1);
            word_counts[i].word[MAX_WORD_LEN - 1] = '\0';
            word_counts[i].count = 1;
        }
        word = strtok(NULL, " ");
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    FILE* logfile = fopen(argv[1], "r");
    if (logfile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    WordCount word_counts[MAX_LINE_LEN];
    memset(word_counts, 0, sizeof(word_counts));

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, logfile)!= NULL) {
        process_line(line, word_counts);
    }

    fclose(logfile);

    printf("Word counts:\n");
    for (int i = 0; i < MAX_LINE_LEN && word_counts[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}