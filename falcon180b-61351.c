//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_LINE_LENGTH 100

typedef struct {
    int start;
    int end;
} ThreadData;

void *palindromeChecker(void *arg) {
    char *line = (char *) arg;
    int length = strlen(line);
    int i = 0;
    while (i < length / 2) {
        if (line[i]!= line[length - i - 1]) {
            printf("Line %d is not a palindrome.\n", *(int *) arg);
            return NULL;
        }
        i++;
    }
    printf("Line %d is a palindrome.\n", *(int *) arg);
    return NULL;
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int lines = 0;
    int threads[MAX_THREADS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lines++;
    }

    fclose(file);

    printf("Total number of lines: %d\n", lines);

    for (int i = 0; i < lines; i++) {
        int threadId = i;
        pthread_create(&threads[threadId], NULL, palindromeChecker, &threadId);
    }

    for (int i = 0; i < lines; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}