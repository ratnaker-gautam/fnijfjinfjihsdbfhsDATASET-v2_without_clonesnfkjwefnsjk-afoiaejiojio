//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define MAX_THREADS 8
#define MAX_CPU 100

char *program_name;
int num_threads;
struct rusage usage;
pthread_t threads[MAX_THREADS];

void *run_thread(void *arg) {
    int i;
    for (i = 0; i < 100000000; i++) {
        asm volatile("" ::: "memory");
    }
    return NULL;
}

int main(int argc, char **argv) {
    program_name = argv[0];
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <num_threads>\n", program_name);
        return 1;
    }
    num_threads = atoi(argv[1]);
    if (num_threads > MAX_THREADS) {
        fprintf(stderr, "Error: num_threads too large\n");
        return 1;
    }
    getrusage(RUSAGE_SELF, &usage);
    printf("Starting %d threads...\n", num_threads);
    int i;
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, run_thread, NULL);
    }
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    getrusage(RUSAGE_SELF, &usage);
    double elapsed_time = (double) usage.ru_utime.tv_sec + (double) usage.ru_utime.tv_usec / 1000000.0;
    double cpu_time = (double) usage.ru_utime.tv_sec + (double) usage.ru_utime.tv_usec / 1000000.0;
    printf("Elapsed time: %lf seconds\n", elapsed_time);
    printf("CPU time: %lf seconds\n", cpu_time);
    return 0;
}