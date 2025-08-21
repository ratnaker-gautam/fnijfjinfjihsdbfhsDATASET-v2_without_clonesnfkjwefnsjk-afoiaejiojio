//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_LOG_LEN 1024
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} word_t;

void analyze_log(char *log_file) {
    FILE *log_fp = fopen(log_file, "r");
    if (!log_fp) {
        perror("Error opening log file");
        return;
    }

    char buffer[MAX_LOG_LEN];
    word_t words[MAX_WORDS];
    int i = 0;

    while (fgets(buffer, MAX_LOG_LEN, log_fp)) {
        char *token = strtok(buffer, " ");
        while (token != NULL && i < MAX_WORDS) {
            words[i].word = token;
            words[i].count = 1;
            token = strtok(NULL, " ");
            i++;
        }
    }

    // Calculate the frequency of each word in the log
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }
    for (int i = 0; i < MAX_LOG_LEN; i++) {
        char *token = buffer + i;
        int j = 0;
        while (token[j] != ' ' && token[j] != '\0') {
            j++;
        }
        if (j > 0) {
            words[token[j - 1] - 'a'].count++;
        }
    }

    // Print the top 10 most frequent words in the log
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%d. %s (%d occurrences)\n", i + 1, words[i].word, words[i].count);
        }
    }

    fclose(log_fp);
}

int main() {
    analyze_log("example_log.txt");
    return 0;
}