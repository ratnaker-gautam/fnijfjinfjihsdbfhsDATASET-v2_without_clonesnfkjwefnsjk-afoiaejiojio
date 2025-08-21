//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_THREADS 10

typedef struct {
    char *input;
    char *output;
    int id;
} thread_data;

void *process_string(void *data) {
    thread_data *t_data = (thread_data *)data;
    char *input = t_data->input;
    char *output = t_data->output;
    int id = t_data->id;

    // Reverse the string
    char reversed[strlen(input)];
    int j = strlen(input) - 1;
    for (int i = 0; i < strlen(input); i++) {
        reversed[i] = input[j];
        j--;
    }
    strcpy(output, reversed);

    // Convert to uppercase
    for (int i = 0; i < strlen(output); i++) {
        output[i] = toupper(output[i]);
    }

    printf("Thread %d finished processing string: %s\n", id, output);
    pthread_exit(0);
}

int main() {
    char input[MAX_THREADS][100];
    char output[MAX_THREADS][100];
    pthread_t threads[MAX_THREADS];

    int num_threads = 0;

    // Get input strings from user
    printf("Enter input strings (enter 'done' when finished):\n");
    while (num_threads < MAX_THREADS && fgets(input[num_threads], 100, stdin)!= NULL) {
        if (strcmp(input[num_threads], "done") == 0) {
            break;
        }
        num_threads++;
    }

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        thread_data *t_data = (thread_data *)malloc(sizeof(thread_data));
        t_data->input = input[i];
        t_data->output = output[i];
        t_data->id = i;
        pthread_create(&threads[i], NULL, process_string, (void *)t_data);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}