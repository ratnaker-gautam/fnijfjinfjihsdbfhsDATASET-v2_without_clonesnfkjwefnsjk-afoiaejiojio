//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_STRING_LENGTH 100
#define NUM_THREADS 5

char strings[NUM_THREADS][MAX_STRING_LENGTH];
int string_lengths[NUM_THREADS];
int num_correct_chars[NUM_THREADS];
pthread_t threads[NUM_THREADS];

void generate_random_string(char* str, int length) {
    for (int i = 0; i < length; i++) {
        str[i] = 'a' + rand() % 26;
    }
    str[length] = '\0';
}

void* type_string(void* arg) {
    int thread_num = *(int*) arg;
    char* str = strings[thread_num];
    int length = string_lengths[thread_num];
    int correct_chars = 0;

    clock_t start_time = clock();

    for (int i = 0; i < length; i++) {
        char c = str[i];
        char input_char;
        scanf("%c", &input_char);

        if (c == input_char) {
            correct_chars++;
        }
    }

    num_correct_chars[thread_num] = correct_chars;
    double elapsed_time = (double) (clock() - start_time) / CLOCKS_PER_SEC;

    printf("Thread %d completed typing in %.2f seconds with %d correct characters.\n", thread_num, elapsed_time, correct_chars);

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        int string_length = rand() % MAX_STRING_LENGTH + 1;
        generate_random_string(strings[i], string_length);
        string_lengths[i] = string_length;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, type_string, (void*) &i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}