//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_LINES 1000
#define MAX_COLUMNS 10
#define MAX_LINE_LENGTH 256

typedef struct {
    char **lines;
    int start;
    int end;
} ThreadData;

void *process_lines(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = data->start; i < data->end; ++i) {
        char *line = data->lines[i];
        char *token = strtok(line, ",");
        printf("Processing line %d: ", i + 1);
        int column_count = 0;
        while (token != NULL) {
            printf("%s ", token);
            token = strtok(NULL, ",");
            column_count++;
        }
        printf("-> Total columns: %d\n", column_count);
    }
    return NULL;
}

int read_csv(const char *filename, char lines[MAX_LINES][MAX_LINE_LENGTH], int *line_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    *line_count = 0;
    while (fgets(lines[*line_count], MAX_LINE_LENGTH, file) != NULL) {
        lines[*line_count][strcspn(lines[*line_count], "\n")] = 0; // Remove new line character
        (*line_count)++;
        if (*line_count >= MAX_LINES) {
            break; // Prevent overflow
        }
    }

    fclose(file);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int line_count;

    // Read CSV
    if (read_csv(argv[1], lines, &line_count) != 0) {
        return 1;
    }

    // Split lines into threads
    pthread_t threads[4];
    ThreadData thread_data[4];
    int lines_per_thread = (line_count + 3) / 4; // Divide lines among threads

    for (int i = 0; i < 4; ++i) {
        thread_data[i].lines = malloc(line_count * sizeof(char *));
        for (int j = 0; j < line_count; ++j) {
            thread_data[i].lines[j] = lines[j];
        }
        thread_data[i].start = i * lines_per_thread;
        thread_data[i].end = (i + 1) * lines_per_thread > line_count ? line_count : (i + 1) * lines_per_thread;

        if (pthread_create(&threads[i], NULL, process_lines, &thread_data[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for threads to finish
    for (int i = 0; i < 4; ++i) {
        pthread_join(threads[i], NULL);
        free(thread_data[i].lines);
    }

    return 0;
}