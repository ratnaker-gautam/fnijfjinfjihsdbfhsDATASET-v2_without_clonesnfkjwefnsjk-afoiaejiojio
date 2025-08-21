//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>

#define PROC_DIR "/proc"

int main() {
    int i, j, num_processes, cpu_percentage;
    char line[1024];
    char process_name[1024];
    char file_path[1024];
    FILE *fp;
    float total_cpu_percentage = 0.0;

    num_processes = 0;

    // Open the /proc directory and read its contents
    sprintf(file_path, "%s", PROC_DIR);
    fp = fopen(file_path, "r");
    if (fp == NULL) {
        printf("Error: could not open /proc directory\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (line[0] == '.' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }

        num_processes++;
    }

    fclose(fp);

    // Read the CPU usage for each process
    for (i = 1; i <= num_processes; i++) {
        sprintf(file_path, "%s/%d/stat", PROC_DIR, i);
        fp = fopen(file_path, "r");
        if (fp == NULL) {
            printf("Error: could not open %s\n", file_path);
            exit(1);
        }

        while (fgets(line, sizeof(line), fp)!= NULL) {
            if (line[0] == '.' || line[0] == '\n' || line[0] == '\r') {
                continue;
            }

            sscanf(line, "cpu %d %d %d %d", &j, &j, &cpu_percentage, &j);

            total_cpu_percentage += cpu_percentage;
        }

        fclose(fp);
    }

    printf("Total CPU Usage: %.2f%%\n", total_cpu_percentage);

    return 0;
}