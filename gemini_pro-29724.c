//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: Linus Torvalds
/*
 * Linus Torvalds style RAM usage monitor
 */

#include <stdio.h>
#include <stdlib.h>

#define PROCFS "/proc"

int main(int argc, char **argv)
{
    FILE *fp;
    char line[1024];
    char *p;
    char *q;
    long total;
    long used;
    long free;
    long buffers;
    long cached;

    if (argc != 1) {
        fprintf(stderr, "Usage: %s\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        p = strchr(line, ':');
        if (p == NULL) {
            continue;
        }

        q = p + 1;
        while (*q == ' ') {
            q++;
        }

        if (strncmp(line, "MemTotal:", 9) == 0) {
            total = atol(q);
        } else if (strncmp(line, "MemFree:", 8) == 0) {
            free = atol(q);
        } else if (strncmp(line, "Buffers:", 8) == 0) {
            buffers = atol(q);
        } else if (strncmp(line, "Cached:", 7) == 0) {
            cached = atol(q);
        } else if (strncmp(line, "MemUsed:", 8) == 0) {
            used = atol(q);
        }
    }

    fclose(fp);

    printf("Total memory: %ld kB\n", total / 1024);
    printf("Used memory: %ld kB\n", used / 1024);
    printf("Free memory: %ld kB\n", free / 1024);
    printf("Buffers: %ld kB\n", buffers / 1024);
    printf("Cached: %ld kB\n", cached / 1024);

    exit(EXIT_SUCCESS);
}