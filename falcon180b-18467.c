//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define KEY_LENGTH 16
#define PLAINFORMAT

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *encrypt(void *arg) {
    char *data = (char *) arg;
    char *key = "secret_key";
    int i, j;

    for (i = 0; i < strlen(data); i++) {
        char plain = data[i];
        int key_index = (i % KEY_LENGTH) % strlen(key);
        char key_char = key[key_index];

        if (isalpha(plain)) {
            if (isupper(plain)) {
                plain = (char) (((int) plain + (int) key_char - 65) % 26 + 65);
            } else {
                plain = (char) (((int) plain + (int) key_char - 97) % 26 + 97);
            }
        } else {
            plain = plain;
        }

        data[i] = plain;
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    char *data = "Hello, world!";
    int i;

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, encrypt, (void *) data);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("%s\n", data);

    return 0;
}