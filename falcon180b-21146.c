//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define CPUS 4
#define MAX_CPU_VALUE 100

typedef struct {
    char name[20];
    int usage;
} cpu_t;

cpu_t cpus[CPUS];

void init_cpus() {
    for (int i = 0; i < CPUS; i++) {
        strcpy(cpus[i].name, "CPU");
        cpus[i].usage = 0;
    }
}

void update_cpu_usage() {
    FILE *fp;
    char filename[50];
    char line[100];
    int i = 0;
    float cpu_percent;

    for (int j = 0; j < CPUS; j++) {
        sprintf(filename, "/proc/%d/stat", j);
        fp = fopen(filename, "r");

        if (fp!= NULL) {
            fgets(line, 100, fp);
            sscanf(line, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &cpus[j].usage);
            fclose(fp);
        } else {
            printf("Error opening /proc/%d/stat\n", j);
            exit(1);
        }
    }
}

void display_cpu_usage() {
    int max_value = 0;

    for (int i = 0; i < CPUS; i++) {
        if (cpus[i].usage > max_value) {
            max_value = cpus[i].usage;
        }
    }

    for (int i = 0; i < CPUS; i++) {
        printf("%-20s", cpus[i].name);

        for (int j = 0; j < max_value; j++) {
            if (j < cpus[i].usage) {
                printf("#");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }
}

int main() {
    init_cpus();

    while (1) {
        update_cpu_usage();
        display_cpu_usage();
        sleep(1);
    }

    return 0;
}