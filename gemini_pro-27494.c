//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: inquisitive
#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <assert.h>
#include <sys/time.h>

typedef struct _ram_usage {
    struct timeval  start;
    struct timeval  end;
    long            total_time;
    long            max_ram;
    long            current_ram;
} ram_usage;

ram_usage run_test(void *(*test_function)(void *)) {
    ram_usage       usage;
    void            *result = NULL;
    struct timeval  start, end;
    pid_t           pid = getpid();
    char            filename[256];
    sprintf(filename, "/proc/%ld/status", (long)pid);

    gettimeofday(&start, NULL);
    result = test_function(result);
    gettimeofday(&end, NULL);
    usage.start = start;
    usage.end   = end;
    usage.total_time = (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_usec - start.tv_usec);
    usage.max_ram = 0;
    usage.current_ram = 0;
    FILE * fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("open");
        exit(EXIT_FAILURE);
    }
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "VmRSS:") != NULL) {
            char *start = strchr(line, ':');
            if (start != NULL) {
                start++;
                while (*start == ' ')
                    start++;
                usage.current_ram = atol(start);
            }
            continue;
        }
        if (strstr(line, "VmHWM:") != NULL) {
            char *start = strchr(line, ':');
            if (start != NULL) {
                start++;
                while (*start == ' ')
                    start++;
                usage.max_ram = atol(start);
            }
            continue;
        }
    }
    fclose(fp);
    return usage;
}

void print_usage(ram_usage usage) {
    printf("Total time: %ld us\n", usage.total_time);
    printf("Max RAM usage: %ld kB\n", usage.max_ram / 1024);
    printf("Current RAM usage: %ld kB\n", usage.current_ram / 1024);
}

void test_malloc(void) {
    for (int i = 0; i < 1000000; i++) {
        char *buffer = (char *)malloc(1024);
        memset(buffer, 0, 1024);
    }
}

void test_realloc(void) {
    char *buffer = (char *)malloc(1024);
    for (int i = 0; i < 1000000; i++) {
        buffer = (char *)realloc(buffer, 1024 * i);
    }
}

void test_calloc(void) {
    for (int i = 0; i < 1000000; i++) {
        char *buffer = (char *)calloc(1024, 1);
        memset(buffer, 0, 1024);
    }
}

int main(void) {
    ram_usage usage;

    usage = run_test(test_malloc);
    print_usage(usage);

    usage = run_test(test_realloc);
    print_usage(usage);

    usage = run_test(test_calloc);
    print_usage(usage);

    return 0;
}