//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define PROC_FILE "/proc/stat"
#define MAX_PROCESSORS 16

void main() {
    FILE *file;
    int i, j, num_processors = 0;
    char line[100];
    float cpu_usage[MAX_PROCESSORS] = {0};
    char processor_name[20];

    // Open the /proc/stat file
    if ((file = fopen(PROC_FILE, "r")) == NULL) {
        printf("Error opening /proc/stat file.\n");
        exit(1);
    }

    // Count the number of processors
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "cpu")) {
            num_processors++;
        }
    }

    // Read the CPU usage for each processor
    rewind(file);
    for (i = 0; i < num_processors; i++) {
        while (fgets(line, sizeof(line), file)!= NULL) {
            if (strstr(line, "cpu")) {
                sscanf(line, "cpu%d %s ", &j, processor_name);
                if (j == i) {
                    sscanf(line, "cpu%d %s %f", &j, processor_name, &cpu_usage[i]);
                    break;
                }
            }
        }
    }

    fclose(file);

    // Print the CPU usage for each processor
    for (i = 0; i < num_processors; i++) {
        printf("\nProcessor %d (%s):\n", i, processor_name);
        printf("CPU Usage: %.2f%%\n\n", cpu_usage[i]);
    }
}