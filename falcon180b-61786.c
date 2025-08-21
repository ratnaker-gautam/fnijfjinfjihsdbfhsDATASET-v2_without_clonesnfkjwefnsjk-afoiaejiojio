//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *filename;
    int linenumber;
} LineInfo;

void print_memory_usage() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *pch;
    int count = 0;
    fp = fopen("/proc/self/maps", "r");

    if (fp == NULL) {
        printf("Error opening file /proc/self/maps\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (strstr(line, "rw-p")!= NULL) {
            pch = strtok(line, " ");
            while (pch!= NULL) {
                if (isdigit(pch[0])) {
                    count++;
                }
                pch = strtok(NULL, " ");
            }
        }
    }

    printf("Total number of lines in /proc/self/maps: %d\n", count);
    fclose(fp);
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *pch;
    int linenumber = 0;
    int num_lines = 0;
    int total_memory_usage = 0;
    int max_memory_usage = 0;
    int min_memory_usage = 1000000000;
    int current_memory_usage = 0;

    fp = fopen("memory_usage.log", "r");

    if (fp == NULL) {
        printf("Error opening file memory_usage.log\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (strstr(line, "Total")!= NULL) {
            pch = strtok(line, " ");
            while (pch!= NULL) {
                if (isdigit(pch[0])) {
                    current_memory_usage = atoi(pch);
                }
                pch = strtok(NULL, " ");
            }
            num_lines++;

            if (num_lines == 1) {
                max_memory_usage = current_memory_usage;
                min_memory_usage = current_memory_usage;
            } else if (current_memory_usage > max_memory_usage) {
                max_memory_usage = current_memory_usage;
            } else if (current_memory_usage < min_memory_usage) {
                min_memory_usage = current_memory_usage;
            }

            total_memory_usage += current_memory_usage;
        }
    }

    printf("Total number of lines in memory_usage.log: %d\n", num_lines);
    printf("Total memory usage: %d bytes\n", total_memory_usage);
    printf("Max memory usage: %d bytes\n", max_memory_usage);
    printf("Min memory usage: %d bytes\n", min_memory_usage);

    fclose(fp);

    return 0;
}