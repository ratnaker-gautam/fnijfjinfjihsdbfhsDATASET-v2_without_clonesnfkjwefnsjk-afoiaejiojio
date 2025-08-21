//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

int line_count;

void* process_log(void* arg) {
    FILE* log_file = (FILE*) arg;
    char line[256];
    while (fgets(line, sizeof(line), log_file)) {
        // Process each line of the log file here
        // Example: Count the number of occurrences of a specific word
        int word_count = 0;
        int word_length = strlen(line);
        for (int i = 0; i < word_length; i++) {
            if (line[i] == 'w') {
                word_count++;
            }
        }
        // Print the word count for each line
        printf("Word count: %d\n", word_count);
        line_count++;
    }
    pthread_exit(NULL);
}

int main() {
    const char* log_file_name = "example.log";
    FILE* log_file = fopen(log_file_name, "r");
    if (log_file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    pthread_t threads[8];
    int num_threads = 8;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], &attr, process_log, (void*) log_file);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(log_file);
    printf("Line count: %d\n", line_count);

    return 0;
}