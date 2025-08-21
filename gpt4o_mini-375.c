//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100
#define MAX_THREADS 4

typedef struct {
    char ***data;
    int rows;
    int columns;
    int thread_id;
} ThreadData;

void *read_csv_part(void *arg) {
    ThreadData *thread_data = (ThreadData *)arg;
    FILE *file = fopen("data.csv", "r");
    if (!file) {
        perror("Failed to open file");
        pthread_exit(NULL);
    }

    int total_lines = 0;
    char line[MAX_LINE_LENGTH];

    // Skip to the start of the thread's portion
    for (int i = 0; i < thread_data->thread_id * (thread_data->rows / MAX_THREADS); i++) {
        if (fgets(line, MAX_LINE_LENGTH, file) == NULL) break;
        total_lines++;
    }

    // Read the thread's portion of the file
    int lines_to_read = thread_data->rows / MAX_THREADS;
    for (int i = 0; i < lines_to_read && fgets(line, MAX_LINE_LENGTH, file); i++) {
        // Process the line
        char *token = strtok(line, ",");
        int col = 0;
        while (token != NULL) {
            thread_data->data[total_lines][col++] = strdup(token);
            token = strtok(NULL, ",");
        }
        total_lines++;
    }

    fclose(file);
    pthread_exit(NULL);
}

void print_data(char ***data, int rows, int columns) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (data[i][j] != NULL) {
                printf("%s", data[i][j]);
                if (j < columns - 1) printf(", ");
            }
        }
        printf("\n");
    }
}

int count_total_lines() {
    FILE *file = fopen("data.csv", "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    int total_lines = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        total_lines++;
    }
    
    fclose(file);
    return total_lines;
}

int main() {
    int total_lines = count_total_lines();
    if (total_lines < 0) return EXIT_FAILURE;

    int columns = MAX_COLUMNS; // Adjust this as needed

    // Allocate memory for data storage
    char ***data = (char ***)malloc(total_lines * sizeof(char **));
    for (int i = 0; i < total_lines; i++) {
        data[i] = (char **)malloc(columns * sizeof(char *));
        for (int j = 0; j < columns; j++) {
            data[i][j] = NULL; // Initialize to NULL
        }
    }

    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    // Create threads for reading CSV
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].data = data;
        thread_data[i].rows = total_lines;
        thread_data[i].columns = columns;
        thread_data[i].thread_id = i;

        pthread_create(&threads[i], NULL, read_csv_part, (void *)&thread_data[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the data from all threads
    print_data(data, total_lines, columns);

    // Free allocated memory
    for (int i = 0; i < total_lines; i++) {
        for (int j = 0; j < columns; j++) {
            free(data[i][j]);
        }
        free(data[i]);
    }
    free(data);
    
    return EXIT_SUCCESS;
}