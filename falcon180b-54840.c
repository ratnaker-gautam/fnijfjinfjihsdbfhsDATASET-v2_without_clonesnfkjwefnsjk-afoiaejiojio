//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

// Function to be timed
void count_chars(char* str, int size)
{
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if (str[i] == 'a')
        {
            count++;
        }
    }
    printf("Number of 'a's: %d\n", count);
}

// Timer function
double get_time()
{
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    // Code to be timed
    clock_gettime(CLOCK_MONOTONIC, &end);
    return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) * 1e-9;
}

// Multi-threaded version of count_chars
void* thread_count_chars(void* arg)
{
    char* str = (char*) arg;
    int size = strlen(str);
    count_chars(str, size);
    return NULL;
}

int main(int argc, char** argv)
{
    if (argc!= 3)
    {
        printf("Usage: %s <string> <number_of_threads>\n", argv[0]);
        return 1;
    }

    char* str = argv[1];
    int num_threads = atoi(argv[2]);

    if (num_threads > MAX_THREADS || num_threads <= 0)
    {
        printf("Invalid number of threads.\n");
        return 1;
    }

    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++)
    {
        pthread_create(&threads[i], NULL, thread_count_chars, (void*) str);
    }

    for (int i = 0; i < num_threads; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}