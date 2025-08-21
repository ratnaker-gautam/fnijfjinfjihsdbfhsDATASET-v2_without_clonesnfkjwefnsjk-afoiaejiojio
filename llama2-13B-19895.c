//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <sys/mman.h>

#define BUFFER_SIZE 1024

typedef struct {
    char *word;
    int frequency;
} word_t;

typedef struct {
    word_t *words;
    int capacity;
    int size;
} log_t;

void init_log(log_t *log) {
    log->words = NULL;
    log->capacity = 0;
    log->size = 0;
}

void add_word(log_t *log, char *word) {
    if (log->size == log->capacity) {
        log->capacity *= 2;
        log->words = realloc(log->words, sizeof(word_t) * log->capacity);
    }
    word_t *new_word = &log->words[log->size];
    new_word->word = word;
    new_word->frequency = 1;
    log->size++;
}

void analyze_log(log_t *log) {
    int i, j;
    word_t *word;
    int max_frequency = 0;

    for (i = 0; i < log->size; i++) {
        word = &log->words[i];
        for (j = i + 1; j < log->size; j++) {
            if (strcmp(word->word, log->words[j].word) == 0) {
                word->frequency += log->words[j].frequency;
                log->words[j].frequency = 0;
                break;
            }
        }
        if (word->frequency > max_frequency) {
            max_frequency = word->frequency;
        }
    }

    for (i = 0; i < log->size; i++) {
        word = &log->words[i];
        if (word->frequency == max_frequency) {
            printf("%s: %d\n", word->word, word->frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    log_t log;
    char buffer[BUFFER_SIZE];
    int fd;

    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 2;
    }

    setvbuf(stdout, buffer, _IOFBF, BUFFER_SIZE);

    init_log(&log);

    while (read(fd, buffer, BUFFER_SIZE) > 0) {
        for (char *p = buffer; *p != '\0'; p++) {
            add_word(&log, p);
        }
    }

    analyze_log(&log);

    close(fd);
    return 0;
}