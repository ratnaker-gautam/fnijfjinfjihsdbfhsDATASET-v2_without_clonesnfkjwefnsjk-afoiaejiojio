//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LOG_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    size_t count;
} word_count_t;

void log_analysis(const char *log_file) {
    FILE *log_fp = fopen(log_file, "r");
    if (!log_fp) {
        perror("Error opening log file");
        return;
    }

    char buffer[MAX_LOG_LENGTH];
    size_t buffer_size = MAX_LOG_LENGTH;
    word_count_t words[10];
    memset(words, 0, sizeof(words));

    while (fgets(buffer, buffer_size, log_fp)) {
        size_t word_start = 0;
        size_t word_end = 0;
        char *word = strtok(buffer, " ");

        while (word != NULL) {
            if (word_end > 0) {
                word_count_t *word_count = &words[word[0] - 'a'];
                word_count->count += word_end;
            }

            word_start = word_end + 1;
            word_end = strcspn(word, " \t\r\n");
            word = word_end == 0 ? NULL : word + word_end;
        }
    }

    for (size_t i = 0; i < sizeof(words) / sizeof(words[0]); i++) {
        if (words[i].count > 0) {
            printf("Top %d words in log file (%d occurrences):\n", 10, words[i].count);
            for (size_t j = 0; j < words[i].count; j++) {
                printf("%c%s", i + 'a', words[i].word + j);
                if (j < words[i].count - 1) {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    fclose(log_fp);
}

int main() {
    log_analysis("example.log");
    return 0;
}