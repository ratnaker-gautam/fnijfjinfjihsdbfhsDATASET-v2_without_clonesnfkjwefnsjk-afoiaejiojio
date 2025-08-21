//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_LINE_LEN 1000
#define WORD_SEPARATORS " \t\r\n\a"

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void init_word_count(WordCount* wc) {
    strcpy(wc->word, "");
    wc->count = 0;
}

int compare_word_counts(const void* a, const void* b) {
    const WordCount* wc1 = a;
    const WordCount* wc2 = b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

char* extract_word(char* line) {
    char* word = strtok(line, WORD_SEPARATORS);

    while (word!= NULL) {
        if (strlen(word) <= MAX_WORD_LEN) {
            strcpy(line, word);
            break;
        } else {
            word = strtok(NULL, WORD_SEPARATORS);
        }
    }

    return line;
}

int main() {
    FILE* logfile;
    char logline[MAX_LINE_LEN];
    WordCount word_counts[100];
    int num_words = 0;

    logfile = fopen("logfile.txt", "r");

    if (logfile == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    while (fgets(logline, MAX_LINE_LEN, logfile)!= NULL) {
        char* line = extract_word(logline);

        if (line[0]!= '\0') {
            init_word_count(&word_counts[num_words]);
            strcpy(word_counts[num_words].word, line);
            num_words++;
        }
    }

    qsort(word_counts, num_words, sizeof(WordCount), compare_word_counts);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(logfile);

    return 0;
}