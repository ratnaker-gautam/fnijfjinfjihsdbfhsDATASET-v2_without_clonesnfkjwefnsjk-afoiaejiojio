//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <string.h>

#define MAX_CPUS 16

typedef struct {
    char *name;
    int id;
    double usage;
} cpu_info;

int main(int argc, char *argv[]) {
    cpu_info cpus[MAX_CPUS];
    int num_cpus = 0;
    FILE *fp;
    char line[1024];

    fp = fopen("/proc/stat", "r");

    if (fp == NULL) {
        printf("Error: could not open /proc/stat\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "cpu", 3) == 0) {
            char *token = strtok(line, " ");
            int cpu_id = atoi(token);

            if (num_cpus >= MAX_CPUS) {
                printf("Error: too many CPUs\n");
                exit(1);
            }

            cpus[num_cpus].id = cpu_id;
            cpus[num_cpus].name = (char *)malloc(sizeof(char) * (strlen("cpu") + 2));
            sprintf(cpus[num_cpus].name, "cpu%d", cpu_id);
            num_cpus++;
        }
    }

    fclose(fp);

    for (int i = 0; i < num_cpus; i++) {
        char filename[1024];
        sprintf(filename, "/sys/devices/system/cpu/cpu%d/cpufreq/cpuinfo_cur_freq", cpus[i].id);

        int fd = open(filename, O_RDONLY);
        if (fd == -1) {
            printf("Error: could not open file %s\n", filename);
            exit(1);
        }

        char buffer[1024];
        int bytes_read = read(fd, buffer, sizeof(buffer));
        close(fd);

        if (bytes_read <= 0) {
            printf("Error: could not read file %s\n", filename);
            exit(1);
        }

        cpus[i].usage = atof(buffer);
    }

    while (1) {
        for (int i = 0; i < num_cpus; i++) {
            printf("%s: %.2f%%\n", cpus[i].name, cpus[i].usage);
        }

        sleep(1);
    }

    return 0;
}