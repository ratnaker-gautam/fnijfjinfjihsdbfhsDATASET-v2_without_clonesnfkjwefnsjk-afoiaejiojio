//MISTRAL-7B DATASET v1.0 Category: CPU usage monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sysinfo.h>
#include <time.h>

#define CPU_FILE "/proc/stat"
#define BUF_SIZE 128

void print_cpu_usage(char* prev_cpu_stat) {
    char cpu_stat[BUF_SIZE];
    int sum_all_cpus = 0, sum_idle = 0;

    if (file_exists(CPU_FILE)) {
        FILE* fp = fopen(CPU_FILE, "r");
        if (fp != NULL) {
            fgets(cpu_stat, BUF_SIZE, fp);
            fclose(fp);

            sscanf(cpu_stat, "%s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
                   &prev_cpu_stat[0], &sum_all_cpus, &sum_all_cpus,
                   &sum_idle, &sum_idle, &sum_idle, &sum_idle, &sum_idle,
                   &sum_idle, &sum_idle, &sum_idle, &sum_idle, &sum_idle,
                   &sum_idle, &sum_idle, &sum_idle, &sum_idle);

            printf("Total CPU usage: %.2f%%\n",
                   (100.0 * (sum_all_cpus - sum_idle)) / sum_all_cpus);
        }
    }
}

int file_exists(const char* filename) {
    struct stat file_stat;
    return stat(filename, &file_stat) == 0;
}

int main() {
    char cpu_stat[BUF_SIZE], prev_cpu_stat[BUF_SIZE] = {0};

    while (1) {
        memset(cpu_stat, 0, BUF_SIZE);

        if (file_exists(CPU_FILE)) {
            FILE* fp = fopen(CPU_FILE, "r");
            if (fp != NULL) {
                fgets(cpu_stat, BUF_SIZE, fp);
                fclose(fp);
            }

            strncpy(prev_cpu_stat, cpu_stat, BUF_SIZE);
            print_cpu_usage(prev_cpu_stat);

            sleep(1);
        }
    }

    return 0;
}