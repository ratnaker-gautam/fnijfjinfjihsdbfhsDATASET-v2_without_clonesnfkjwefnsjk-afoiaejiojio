//Falcon-180B DATASET v1.0 Category: Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/timeb.h>

#define MAX_BUF_SIZE 1024
#define NUM_THREADS 4

typedef struct {
    int id;
    char *input_buf;
    char *output_buf;
    int buf_size;
} thread_data_t;

void *encrypt_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char *input_buf = data->input_buf;
    char *output_buf = data->output_buf;
    int buf_size = data->buf_size;

    for (int i = 0; i < buf_size; i++) {
        if (isalpha(input_buf[i])) {
            output_buf[i] = input_buf[i] + 3;
        } else {
            output_buf[i] = input_buf[i];
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    char input_buf[MAX_BUF_SIZE];
    printf("Enter the string to be encrypted: ");
    fgets(input_buf, MAX_BUF_SIZE, stdin);
    input_buf[strcspn(input_buf, "\n")] = '\0';

    int buf_size = strlen(input_buf);

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].input_buf = input_buf;
        data[i].output_buf = (char *) malloc(buf_size * sizeof(char));
        data[i].buf_size = buf_size / NUM_THREADS;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, encrypt_thread, (void *) &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Encrypted string: ");
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("%s", data[i].output_buf);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        free(data[i].output_buf);
    }

    return 0;
}