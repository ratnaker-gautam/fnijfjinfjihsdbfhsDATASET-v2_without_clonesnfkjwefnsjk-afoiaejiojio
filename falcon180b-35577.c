//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/resource.h>

#define MAX_CPU_USAGE 100
#define DELAY_TIME 2 // in seconds

int main() {
    int i, j, max_cpu_usage;
    float cpu_usage;
    struct rusage usage;
    char *cpu_usage_str[MAX_CPU_USAGE];

    for (i = 0; i < MAX_CPU_USAGE; i++) {
        cpu_usage_str[i] = (char*)malloc(20 * sizeof(char));
        sprintf(cpu_usage_str[i], "%.0f%%", 0);
    }

    while (1) {
        getrusage(RUSAGE_SELF, &usage);
        cpu_usage = ((float)usage.ru_utime.tv_sec + (float)usage.ru_utime.tv_usec / 1000000.0) / (float)DELAY_TIME;
        max_cpu_usage = 0;

        for (i = 0; i < MAX_CPU_USAGE; i++) {
            if (cpu_usage >= i * 5) {
                sprintf(cpu_usage_str[i], "%.0f%%", (int)(cpu_usage * 100));
                if (i > max_cpu_usage) {
                    max_cpu_usage = i;
                }
            } else {
                strcpy(cpu_usage_str[i], "  ");
            }
        }

        for (i = 0; i < max_cpu_usage; i++) {
            printf("%s ", cpu_usage_str[i]);
        }

        printf("\n");

        for (i = 0; i < MAX_CPU_USAGE; i++) {
            free(cpu_usage_str[i]);
        }
    }

    return 0;
}