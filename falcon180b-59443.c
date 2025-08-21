//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 10
#define MAX_HEX_CHARS 8

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    char hex[MAX_HEX_CHARS];
    int thread_id;
} thread_data_t;

void *convert_to_hex(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int thread_id = data->thread_id;

    char *decimal_str = (char *) malloc(33 * sizeof(char));
    sprintf(decimal_str, "Thread %d: Converting %s to hexadecimal...", thread_id, data->hex);
    printf("%s\n", decimal_str);
    free(decimal_str);

    char hex_str[MAX_HEX_CHARS];
    sprintf(hex_str, "%X", thread_id);

    strcpy(data->hex, hex_str);

    pthread_mutex_lock(&lock);
    printf("Thread %d: Hexadecimal conversion complete: %s\n", thread_id, data->hex);
    pthread_mutex_unlock(&lock);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i;
        strcpy(data[i].hex, "");
        pthread_create(&threads[i], NULL, convert_to_hex, &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}