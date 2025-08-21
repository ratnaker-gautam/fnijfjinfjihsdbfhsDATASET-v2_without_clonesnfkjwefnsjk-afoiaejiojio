//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000
#define NO_OF_THREADS 4

struct thread_data {
    char *string;
    int start_index;
    int end_index;
};

void *reverse_string(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    char *string = data->string;
    int start_index = data->start_index;
    int end_index = data->end_index;

    for (int i = start_index; i < end_index; i++) {
        char temp = string[i];
        string[i] = string[end_index - i - 1];
        string[end_index - i - 1] = temp;
    }

    printf("Thread %d has reversed the string.\n", data->start_index);
}

int main() {
    char input_string[MAX_SIZE];
    int no_of_threads, thread_size;
    char *output_string;

    printf("Enter a string: ");
    scanf("%s", input_string);

    no_of_threads = NO_OF_THREADS;
    thread_size = strlen(input_string) / no_of_threads;

    output_string = (char *) malloc(strlen(input_string) + 1);

    pthread_t threads[NO_OF_THREADS];
    struct thread_data data[NO_OF_THREADS];

    for (int i = 0; i < NO_OF_THREADS; i++) {
        data[i].string = output_string;
        data[i].start_index = i * thread_size;
        data[i].end_index = (i == NO_OF_THREADS - 1)? strlen(input_string) : (i + 1) * thread_size;

        pthread_create(&threads[i], NULL, reverse_string, &data[i]);
    }

    for (int i = 0; i < NO_OF_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Reversed string: %s\n", output_string);

    return 0;
}