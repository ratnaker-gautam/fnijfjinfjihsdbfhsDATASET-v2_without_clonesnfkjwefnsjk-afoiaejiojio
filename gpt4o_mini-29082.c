//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000
#define MAX_SUMMARY_LINES 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int total_words;
} WordCounter;

typedef struct {
    char *input_text;
    WordCounter *word_counter;
} ThreadData;

void *count_words(void *data) {
    ThreadData *thread_data = (ThreadData *)data;
    char *text = thread_data->input_text;
    WordCounter *wc = thread_data->word_counter;

    char *token = strtok(text, " \n\r\t.,;:\"()[]{}!?");
    while (token != NULL) {
        for (int i = 0; i < wc->total_words; i++) {
            if (strcmp(wc->words[i].word, token) == 0) {
                wc->words[i].count++;
                break;
            }
        }

        if (wc->total_words < MAX_WORDS) {
            strcpy(wc->words[wc->total_words].word, token);
            wc->words[wc->total_words].count = 1;
            wc->total_words++;
        }

        token = strtok(NULL, " \n\r\t.,;:\"()[]{}!?");
    }

    return NULL;
}

void sort_words(WordCounter *wc) {
    for (int i = 0; i < wc->total_words - 1; i++) {
        for (int j = 0; j < wc->total_words - i - 1; j++) {
            if (wc->words[j].count < wc->words[j + 1].count) {
                WordCount temp = wc->words[j];
                wc->words[j] = wc->words[j + 1];
                wc->words[j + 1] = temp;
            }
        }
    }
}

void print_summary(WordCounter *wc) {
    printf("Summary:\n");
    for (int i = 0; i < MAX_SUMMARY_LINES && i < wc->total_words; i++) {
        printf("%s: %d\n", wc->words[i].word, wc->words[i].count);
    }
}

void usage(const char *prog_name) {
    printf("Usage: %s <file-path>\n", prog_name);
}

char *read_file(const char *file_path) {
    FILE *file = fopen(file_path, "r");
    if (!file) {
        perror("Could not open file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *content = (char *)malloc(length + 1);
    fread(content, 1, length, file);
    content[length] = '\0'; // Null-terminate the string

    fclose(file);
    return content;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    char *input_text = read_file(argv[1]);
    if (!input_text) {
        return EXIT_FAILURE;
    }

    WordCounter word_counter = {.total_words = 0};
    ThreadData thread_data = {.input_text = input_text, .word_counter = &word_counter};

    pthread_t thread;
    pthread_create(&thread, NULL, count_words, (void *)&thread_data);
    pthread_join(thread, NULL);

    sort_words(&word_counter);
    print_summary(&word_counter);

    free(input_text);
    return EXIT_SUCCESS;
}