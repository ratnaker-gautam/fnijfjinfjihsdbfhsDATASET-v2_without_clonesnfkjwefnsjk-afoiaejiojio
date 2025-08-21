//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PROC_FILE "/proc/stat"
#define CPUTIME_IDX (2)

int main() {
    FILE *fp;
    char buf[1024];
    int total_cpu_time = 0;
    int prev_total_cpu_time = 0;
    int cpu_percentage = 0;
    int i = 0;

    if ((fp = fopen(PROC_FILE, "r")) == NULL) {
        printf("Error: could not open %s\n", PROC_FILE);
        exit(1);
    }

    while (fgets(buf, sizeof(buf), fp)!= NULL) {
        if (i == CPUTIME_IDX) {
            sscanf(buf, "%*s %*s %*s %*s %*s %d", &total_cpu_time);
            break;
        }
        i++;
    }

    fclose(fp);

    while (1) {
        if ((fp = fopen(PROC_FILE, "r")) == NULL) {
            printf("Error: could not open %s\n", PROC_FILE);
            exit(1);
        }

        while (fgets(buf, sizeof(buf), fp)!= NULL) {
            if (i == CPUTIME_IDX) {
                sscanf(buf, "%*s %*s %*s %*s %d", &total_cpu_time);
                break;
            }
            i++;
        }

        fclose(fp);

        if (prev_total_cpu_time == 0) {
            sleep(1);
            continue;
        }

        cpu_percentage = ((total_cpu_time - prev_total_cpu_time) * 100) / (total_cpu_time - prev_total_cpu_time);
        printf("CPU usage: %d%%\n", cpu_percentage);

        prev_total_cpu_time = total_cpu_time;
        sleep(1);
    }

    return 0;
}