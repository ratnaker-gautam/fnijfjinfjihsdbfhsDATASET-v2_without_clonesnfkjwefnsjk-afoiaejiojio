//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 10
#define MAX_LINE_LENGTH 1000

typedef struct {
    char *input;
    char *output;
    int start;
    int end;
} thread_data_t;

void *beautify_html(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char *input = data->input;
    char *output = data->output;
    int start = data->start;
    int end = data->end;

    for (int i = start; i < end; i++) {
        if (input[i] == '<') {
            int j = i + 1;
            while (input[j]!= '>' && j < end) {
                j++;
            }
            int tag_length = j - i - 1;
            if (tag_length > MAX_LINE_LENGTH) {
                output[i] = '\n';
                i++;
                for (int k = i; k < j; k++) {
                    output[k] = input[k];
                }
            } else {
                for (int k = i; k < j; k++) {
                    output[k] = input[k];
                }
            }
            i = j;
        } else if (input[i] == '\n') {
            output[i] = '\n';
        } else {
            output[i] = input[i];
        }
    }

    return NULL;
}

int main() {
    char *input = "<html><body><p>Hello, world!</p></body></html>";
    char *output = malloc(strlen(input) + 1);
    memcpy(output, input, strlen(input));

    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    int num_threads = 0;
    int num_chars = strlen(input);
    int chunk_size = num_chars / MAX_THREADS;

    for (int i = 0; i < MAX_THREADS; i++) {
        if (num_threads >= MAX_THREADS) {
            break;
        }
        int start = i * chunk_size;
        int end = (i == MAX_THREADS - 1)? num_chars : (i + 1) * chunk_size;
        data[num_threads].input = input;
        data[num_threads].output = output;
        data[num_threads].start = start;
        data[num_threads].end = end;
        pthread_create(&threads[num_threads], NULL, beautify_html, &data[num_threads]);
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("%s\n", output);
    free(output);

    return 0;
}