//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_LINE_LENGTH 1000

typedef struct {
    char input_line[MAX_LINE_LENGTH];
    char *output_date;
    int thread_id;
} thread_data;

void *process_line(void *data) {
    thread_data *thread_info = (thread_data *) data;
    char *date_str = strtok(thread_info->input_line, ",");
    struct tm tm;
    strptime(date_str, "%d/%m/%Y", &tm);
    char *date_output = asctime(&tm);
    thread_info->output_date = date_output;
    return NULL;
}

int main() {
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: cannot open input file\n");
        exit(1);
    }

    thread_data threads[MAX_THREADS];
    pthread_t thread_ids[MAX_THREADS];

    int num_threads = 0;
    while (fgets(threads[num_threads].input_line, MAX_LINE_LENGTH, input_file)!= NULL) {
        threads[num_threads].thread_id = num_threads;
        num_threads++;
        if (num_threads == MAX_THREADS) {
            break;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&thread_ids[i], NULL, process_line, &threads[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(thread_ids[i], NULL);
    }

    for (int i = 0; i < num_threads; i++) {
        printf("Thread %d output: %s\n", threads[i].thread_id, threads[i].output_date);
    }

    fclose(input_file);
    return 0;
}