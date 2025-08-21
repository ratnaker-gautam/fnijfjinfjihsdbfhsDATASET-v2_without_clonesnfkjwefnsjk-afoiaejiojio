//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 20
#define MAX_LINE_LENGTH 1000

int num_threads = 0;
pthread_t threads[MAX_THREADS];

void *check_palindrome(void *arg) {
    char *line = (char *) arg;
    int len = strlen(line);
    int i = 0;
    int j = len - 1;

    while (i < j) {
        if (line[i]!= line[j]) {
            printf("Line %d is not a palindrome.\n", num_threads);
            pthread_exit(0);
        }
        i++;
        j--;
    }

    printf("Line %d is a palindrome.\n", num_threads);
    pthread_exit(0);
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        num_threads++;
        pthread_create(&threads[num_threads-1], NULL, check_palindrome, (void *) line);
    }

    fclose(fp);

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}