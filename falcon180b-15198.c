//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUF_SIZE 1024

typedef struct {
    char filename[BUF_SIZE];
    float cpu_usage;
} process;

void read_processes(process *processes, int *count) {
    FILE *fp;
    char line[BUF_SIZE];
    char *token;
    int i = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        perror("Error opening /proc/stat");
        exit(1);
    }

    while (fgets(line, BUF_SIZE, fp)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL && strcmp(token, "cpu") == 0) {
            token = strtok(NULL, " ");
            if (token!= NULL) {
                strcpy(processes[i].filename, token);
                processes[i].cpu_usage = atof(line) / (float)sysconf(_SC_CLK_TCK);
                i++;
            }
        }
    }

    *count = i;
    fclose(fp);
}

void print_processes(process *processes, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%s %.2f\n", processes[i].filename, processes[i].cpu_usage);
    }
}

int main() {
    process processes[BUF_SIZE];
    int count = 0;

    read_processes(processes, &count);
    print_processes(processes, count);

    return 0;
}