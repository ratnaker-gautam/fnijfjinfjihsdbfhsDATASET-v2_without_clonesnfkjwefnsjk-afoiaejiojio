//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int a = 0, b = 0, c = 0;
int x = 0, y = 0, z = 0;
int sum = 0;

void *add(void *param) {
    int i = 0;
    while (i < 100000) {
        a++;
        b++;
        c++;
        i++;
    }
    return NULL;
}

void *sub(void *param) {
    int i = 0;
    while (i < 100000) {
        x--;
        y--;
        z--;
        i++;
    }
    return NULL;
}

void *mul(void *param) {
    int i = 0;
    while (i < 100000) {
        sum += a * b * c;
        i++;
    }
    return NULL;
}

int main() {
    pthread_t thread_id[3];
    int i = 0;

    pthread_create(&thread_id[0], NULL, add, NULL);
    pthread_create(&thread_id[1], NULL, sub, NULL);
    pthread_create(&thread_id[2], NULL, mul, NULL);

    for (i = 0; i < 3; i++) {
        pthread_join(thread_id[i], NULL);
    }

    printf("Sum = %d\n", sum);

    return 0;
}