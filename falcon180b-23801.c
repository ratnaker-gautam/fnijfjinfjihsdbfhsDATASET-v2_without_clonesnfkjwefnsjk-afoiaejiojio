//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 10
#define MAX_KEY_SIZE 50
#define MAX_VALUE_SIZE 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} TableRow;

TableRow table[100];
int numRows = 0;

void *searchThread(void *arg) {
    char *key = (char *) arg;
    int i;

    for (i = 0; i < numRows; i++) {
        if (strcmp(table[i].key, key) == 0) {
            printf("Found key: %s, value: %s\n", key, table[i].value);
            return NULL;
        }
    }

    printf("Key not found: %s\n", key);
    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[MAX_THREADS];

    for (i = 0; i < 10; i++) {
        sprintf(table[i].key, "key_%d", i);
        sprintf(table[i].value, "value_%d", i);
        numRows++;
    }

    for (i = 0; i < numRows; i++) {
        printf("Table row %d: key=%s, value=%s\n", i, table[i].key, table[i].value);
    }

    for (i = 0; i < numRows; i++) {
        pthread_create(&threads[i], NULL, searchThread, (void *) table[i].key);
    }

    for (i = 0; i < numRows; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}