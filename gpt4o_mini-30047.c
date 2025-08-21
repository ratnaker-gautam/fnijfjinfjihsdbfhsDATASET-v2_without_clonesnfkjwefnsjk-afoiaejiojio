//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_LOG_FILES 10
#define MAX_LINE_LENGTH 256
#define KEYWORD_COUNT 2

// Struct to hold data for each thread
typedef struct {
    char *filename;
    int count[KEYWORD_COUNT];
} ThreadData;

// Keywords to search for
const char *keywords[KEYWORD_COUNT] = {
    "ERROR",
    "WARNING"
};

// Function to process a log file
void *process_log_file(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    FILE *file = fopen(data->filename, "r");
    char line[MAX_LINE_LENGTH];

    if (file == NULL) {
        perror("Failed to open file");
        pthread_exit(NULL);
    }

    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < KEYWORD_COUNT; i++) {
            if (strstr(line, keywords[i])) {
                data->count[i]++;
            }
        }
    }

    fclose(file);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file1> <log_file2> ... <log_fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_LOG_FILES];
    ThreadData threadData[MAX_LOG_FILES];

    for (int i = 1; i < argc && i < MAX_LOG_FILES + 1; i++) {
        threadData[i - 1].filename = argv[i];
        memset(threadData[i - 1].count, 0, sizeof(threadData[i - 1].count));

        if (pthread_create(&threads[i - 1], NULL, process_log_file, (void *)&threadData[i - 1]) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
    }

    // Join all threads
    for (int i = 0; i < argc - 1 && i < MAX_LOG_FILES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Summarizing the results
    printf("Log Analysis Summary:\n");
    for (int i = 0; i < KEYWORD_COUNT; i++) {
        int total_count = 0;
        for (int j = 0; j < argc - 1 && j < MAX_LOG_FILES; j++) {
            total_count += threadData[j].count[i];
        }
        printf("Total occurrences of %s: %d\n", keywords[i], total_count);
    }

    return EXIT_SUCCESS;
}