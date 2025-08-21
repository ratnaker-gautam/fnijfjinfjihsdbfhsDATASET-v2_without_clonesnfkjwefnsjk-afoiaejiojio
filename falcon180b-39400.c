//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000000
#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    WordCount *words;
    int size;
} WordList;

void add_word(WordList *list, char *word) {
    int i;
    for (i = 0; i < list->size; i++) {
        if (strcmp(list->words[i].word, word) == 0) {
            list->words[i].count++;
            return;
        }
    }
    list->words = realloc(list->words, sizeof(WordCount) * (list->size + 1));
    list->words[list->size].word = strdup(word);
    list->words[list->size].count = 1;
    list->size++;
}

void print_word_list(WordList *list) {
    int i;
    for (i = 0; i < list->size; i++) {
        printf("%s: %d\n", list->words[i].word, list->words[i].count);
    }
}

int main() {
    FILE *log_file;
    char log_buffer[MAX_LOG_SIZE];
    char line_buffer[MAX_LINE_SIZE];
    char word_buffer[MAX_WORD_SIZE];
    WordList word_list = { NULL, 0 };

    log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(log_buffer, MAX_LOG_SIZE, log_file)!= NULL) {
        int line_count = 0;
        char *ptr = strtok(log_buffer, "\n");
        while (ptr!= NULL) {
            strncpy(line_buffer, ptr, MAX_LINE_SIZE);
            line_buffer[MAX_LINE_SIZE - 1] = '\0';
            char *word_ptr = strtok(line_buffer, " ");
            while (word_ptr!= NULL) {
                strncpy(word_buffer, word_ptr, MAX_WORD_SIZE);
                word_buffer[MAX_WORD_SIZE - 1] = '\0';
                add_word(&word_list, word_buffer);
                word_ptr = strtok(NULL, " ");
            }
            ptr = strtok(NULL, "\n");
            line_count++;
        }
    }

    print_word_list(&word_list);

    fclose(log_file);
    return 0;
}