//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_THREADS 16

int num_lines = 0;
char **lines = NULL;
int num_threads = 0;
pthread_t threads[MAX_NUM_THREADS];

void *check_palindrome(void *arg) {
    int thread_id = (int) arg;
    char *line = lines[thread_id];
    int len = strlen(line);
    bool is_palindrome = true;

    for (int i = 0; i < len / 2; i++) {
        if (tolower(line[i])!= tolower(line[len - 1 - i])) {
            is_palindrome = false;
            break;
        }
    }

    printf("Thread %d: \"%s\" is %s a palindrome.\n", thread_id, line, is_palindrome? "" : "not");

    return NULL;
}

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    FILE *input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(input_buffer, MAX_LINE_LENGTH, input_file)!= NULL) {
        num_lines++;
        lines = realloc(lines, num_lines * sizeof(char *));
        lines[num_lines - 1] = strdup(input_buffer);
    }

    fclose(input_file);

    num_threads = num_lines / 2;
    if (num_lines % 2!= 0) {
        num_threads++;
    }

    pthread_t *thread_ids = malloc(num_threads * sizeof(pthread_t));

    for (int i = 0; i < num_threads; i++) {
        int thread_id = i;
        pthread_create(&thread_ids[i], NULL, check_palindrome, (void *) thread_id);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(thread_ids[i], NULL);
    }

    free(thread_ids);
    for (int i = 0; i < num_lines; i++) {
        free(lines[i]);
    }
    free(lines);

    return 0;
}