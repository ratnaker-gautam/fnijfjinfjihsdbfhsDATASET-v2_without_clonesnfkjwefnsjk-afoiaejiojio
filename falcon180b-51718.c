//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define MAX_LINE_LEN 1024
#define MAX_NUM_THREADS 100

// Function to be executed by each thread
void *threadFunc(void *arg) {
    char *line = (char *) arg;
    int i;

    // Count the number of vowels in the line
    int vowelCount = 0;
    for (i = 0; line[i]!= '\0'; i++) {
        if (line[i] == 'a' || line[i] == 'e' || line[i] == 'i' ||
            line[i] == 'o' || line[i] == 'u') {
            vowelCount++;
        }
    }

    // Print the result
    printf("Thread %d counted %d vowels in line '%s'\n", (int) pthread_self(), vowelCount, line);

    return NULL;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    pthread_t threads[MAX_NUM_THREADS];
    int numThreads = 0;

    // Open the input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Failed to open input file - %s\n", strerror(errno));
        exit(1);
    }

    // Read lines from the input file and create threads to process them
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        pthread_create(&threads[numThreads], NULL, threadFunc, (void *) line);
        numThreads++;
    }

    // Join all threads
    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Close the input file
    fclose(fp);

    return 0;
}