//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_KEYS 1000
#define MAX_VALUES 10000

typedef struct {
    char key[20];
    int value;
} record;

record database[MAX_KEYS];
int database_size;

pthread_mutex_t lock;

void *worker(void *arg) {
    char command[50];
    int key_index;

    while (1) {
        pthread_mutex_lock(&lock);
        if (database_size == 0) {
            pthread_mutex_unlock(&lock);
            break;
        }
        pthread_mutex_unlock(&lock);

        printf("Enter command (insert/delete/search/exit): ");
        scanf("%s", command);

        if (strcmp(command, "insert") == 0) {
            printf("Enter key: ");
            scanf("%s", database[database_size].key);
            printf("Enter value: ");
            scanf("%d", &database[database_size].value);
            database_size++;
        } else if (strcmp(command, "delete") == 0) {
            printf("Enter key: ");
            scanf("%s", command);
            for (key_index = 0; key_index < database_size; key_index++) {
                if (strcmp(command, database[key_index].key) == 0) {
                    memmove(&database[key_index], &database[key_index + 1], sizeof(record) * (database_size - key_index - 1));
                    database_size--;
                    break;
                }
            }
        } else if (strcmp(command, "search") == 0) {
            printf("Enter key: ");
            scanf("%s", command);
            for (key_index = 0; key_index < database_size; key_index++) {
                if (strcmp(command, database[key_index].key) == 0) {
                    printf("Value: %d\n", database[key_index].value);
                    break;
                }
            }
        } else if (strcmp(command, "exit") == 0) {
            break;
        }
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, worker, NULL);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}