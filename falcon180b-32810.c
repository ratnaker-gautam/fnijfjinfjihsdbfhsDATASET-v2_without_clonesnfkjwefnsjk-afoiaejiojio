//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define CPU_STAT_FILE "/proc/stat"
#define TOTAL_CPUS 4

typedef struct {
    char name[20];
    int cpu_percent;
} CpuUsage;

int main() {
    CpuUsage cpus[TOTAL_CPUS];
    FILE *file;
    int i, j, found = 0;
    char line[80];

    file = fopen(CPU_STAT_FILE, "r");
    if (file == NULL) {
        printf("Error opening %s\n", CPU_STAT_FILE);
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "cpu", 3) == 0) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Error parsing %s\n", CPU_STAT_FILE);
        exit(1);
    }

    for (i = 0; i < TOTAL_CPUS; i++) {
        memset(cpus[i].name, 0, sizeof(cpus[i].name));
        cpus[i].cpu_percent = 0;
    }

    rewind(file);

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "cpu", 3) == 0) {
            sscanf(line, "cpu%d %s %*s %*s %*s %*s %d", &i, cpus[i].name, &cpus[i].cpu_percent);
        }
    }

    for (i = 0; i < TOTAL_CPUS; i++) {
        printf("CPU %d: %s %d%%\n", i, cpus[i].name, cpus[i].cpu_percent);
    }

    fclose(file);

    return 0;
}