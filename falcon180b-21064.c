//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUF_SIZE 1024

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

struct thread_data {
    int id;
    char in_buf[BUF_SIZE];
    char out_buf[BUF_SIZE];
};

void *encrypt_thread(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int id = data->id;
    char *in_buf = data->in_buf;
    char *out_buf = data->out_buf;

    pthread_mutex_lock(&mutex);
    printf("Thread %d encrypting...\n", id);
    for (int i = 0; i < strlen(in_buf); i++) {
        out_buf[i] = in_buf[i] ^ 'k';
    }
    printf("Thread %d done.\n", id);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void *decrypt_thread(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int id = data->id;
    char *in_buf = data->in_buf;
    char *out_buf = data->out_buf;

    pthread_mutex_lock(&mutex);
    printf("Thread %d decrypting...\n", id);
    for (int i = 0; i < strlen(in_buf); i++) {
        out_buf[i] = in_buf[i] ^ 'k';
    }
    printf("Thread %d done.\n", id);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        strcpy(data[i].in_buf, "Hello, World!");
        strcpy(data[i].out_buf, "");
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, encrypt_thread, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}