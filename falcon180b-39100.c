//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_CPU_USAGE 100

// Function to get current CPU usage
int get_cpu_usage() {
    FILE *file;
    char filename[100];
    int cpu_usage = 0;

    sprintf(filename, "/proc/%d/stat", getpid());
    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    char line[100];
    fgets(line, 100, file);
    fclose(file);

    sscanf(line, "%*s %*s %*s %*s %*s %*s %d", &cpu_usage);

    return cpu_usage;
}

// Function to display CPU usage in a bar graph
void display_cpu_usage(int cpu_usage) {
    int num_bars = MAX_CPU_USAGE / 10;
    int bar_width = MAX_CPU_USAGE / num_bars;

    for (int i = 0; i < num_bars; i++) {
        int num_hashes = (cpu_usage / (MAX_CPU_USAGE / num_bars)) * bar_width;

        for (int j = 0; j < bar_width; j++) {
            if (j < num_hashes) {
                printf("#");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }
}

int main() {
    int cpu_usage;

    while (1) {
        cpu_usage = get_cpu_usage();
        display_cpu_usage(cpu_usage);

        sleep(1);
    }

    return 0;
}