//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#define BUF_SIZE 1024

typedef struct {
    char name[20];
    int usage;
} process;

void sort(process *arr, int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j].usage < arr[j+1].usage) {
                process temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    FILE *fp;
    char path[1024];
    char line[1024];
    process arr[100];
    int i, j, n, count = 0;
    int max_usage = 0;
    int min_usage = INT_MAX;
    int total_usage = 0;

    sprintf(path, "/proc/%d/stat", getpid());
    fp = fopen(path, "r");
    if (fp == NULL) {
        printf("Error: Failed to open file %s\n", path);
        exit(1);
    }

    while (fgets(line, BUF_SIZE, fp)!= NULL) {
        if (strstr(line, "cpu")!= NULL) {
            sscanf(line, "cpu %d %d %d %d", &arr[count].usage, &arr[count].usage, &arr[count].usage, &arr[count].usage);
            count++;
        }
    }

    n = count;
    sort(arr, n);

    for (i = 0; i < n; i++) {
        total_usage += arr[i].usage;
        if (arr[i].usage > max_usage) {
            max_usage = arr[i].usage;
        }
        if (arr[i].usage < min_usage) {
            min_usage = arr[i].usage;
        }
    }

    printf("Process Name\tCPU Usage\n");
    for (i = 0; i < n; i++) {
        printf("%s\t\t%.2f%%\n", arr[i].name, (float)arr[i].usage/total_usage*100);
    }

    printf("\nMaximum CPU Usage: %.2f%% by %s\n", (float)max_usage/total_usage*100, arr[0].name);
    printf("Minimum CPU Usage: %.2f%% by %s\n", (float)min_usage/total_usage*100, arr[0].name);

    return 0;
}