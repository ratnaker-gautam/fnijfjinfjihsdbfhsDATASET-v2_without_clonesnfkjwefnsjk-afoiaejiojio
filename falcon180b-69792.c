//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/sysinfo.h>

#define NUM_PROCS 10
#define SAMPLE_INTERVAL 1 // in seconds

typedef struct {
    pid_t pid;
    char name[16];
    int cpu_usage;
} proc_info_t;

int main() {
    int num_procs = 0;
    proc_info_t procs[NUM_PROCS];
    char filename[64];
    FILE *fp;
    int i, j;

    sprintf(filename, "/proc/self/status");
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening %s\n", filename);
        exit(1);
    }

    while (fgets(filename, sizeof(filename), fp)!= NULL) {
        if (strstr(filename, "Name:")!= NULL) {
            strcpy(procs[num_procs].name, filename + 6);
            procs[num_procs].pid = getpid();
            num_procs++;
        }
    }

    fclose(fp);

    while (1) {
        sleep(SAMPLE_INTERVAL);

        for (i = 0; i < num_procs; i++) {
            sprintf(filename, "/proc/%d/stat", procs[i].pid);
            fp = fopen(filename, "r");
            if (fp == NULL) {
                printf("Error opening %s\n", filename);
                continue;
            }

            if (fgets(filename, sizeof(filename), fp) == NULL) {
                printf("Error reading %s\n", filename);
                fclose(fp);
                continue;
            }

            procs[i].cpu_usage = 0;
            sscanf(filename, "%*d %*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &procs[i].cpu_usage);

            fclose(fp);
        }

        for (i = 0; i < num_procs; i++) {
            printf("%s : %d%%\n", procs[i].name, procs[i].cpu_usage);
        }
    }

    return 0;
}