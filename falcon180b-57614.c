//Falcon-180B DATASET v1.0 Category: Recursive ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random string of given length
char *generateRandomString(int length) {
    char *result = malloc(length + 1);
    if (result == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        result[i] = rand() % 26 + 'a';
    }
    result[length] = '\0';
    return result;
}

// Recursive function to print a string in reverse order
void printReverse(char *str, int length) {
    if (length <= 0) {
        return;
    }
    printf("%c", str[length - 1]);
    printReverse(str, length - 1);
}

// Asynchronous task to generate a random string and print it in reverse order
void asyncTask(void *arg) {
    int length = *(int *)arg;
    char *str = generateRandomString(length);
    printf("Generated string: %s\n", str);
    printReverse(str, length);
    free(str);
}

int main() {
    int numThreads = 5;
    pthread_t threads[numThreads];

    // Create threads
    for (int i = 0; i < numThreads; i++) {
        pthread_create(&threads[i], NULL, asyncTask, (void *)&i);
    }

    // Join threads
    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}