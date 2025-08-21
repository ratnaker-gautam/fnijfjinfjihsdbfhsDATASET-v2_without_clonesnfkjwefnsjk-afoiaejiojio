//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_SIZE 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void read_log(char *filename) {
    FILE *log_file;
    char line[MAX_LOG_SIZE];
    char *word_start = NULL;
    char *word_end = NULL;
    int line_num = 0;

    log_file = fopen(filename, "r");
    if (log_file == NULL) {
        printf("Error opening log file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LOG_SIZE, log_file)!= NULL) {
        line_num++;

        // remove newline character
        line[strcspn(line, "\n")] = '\0';

        // convert to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // find words
        word_start = line;
        while ((word_end = strpbrk(word_start, " \t\r\n"))!= NULL) {
            *word_end = '\0';
            if (strlen(word_start) > 0) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: maximum number of words reached\n");
                    exit(1);
                }
                strcpy(words[num_words].word, word_start);
                words[num_words].count = 1;
                num_words++;
            }
            word_start = word_end + 1;
        }
    }

    fclose(log_file);
}

void print_word_counts() {
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }

    read_log(argv[1]);
    print_word_counts();

    return 0;
}