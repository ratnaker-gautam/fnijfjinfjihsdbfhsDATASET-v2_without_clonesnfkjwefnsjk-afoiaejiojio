//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PROC_FILE "/proc/stat"
#define TOTAL_CPUS 4

int main() {
    FILE *fp;
    char line[1024];
    int i, j, cpu_count, cpu_percentage[TOTAL_CPUS];
    float total_cpu_percentage, idle_cpu_percentage;

    if ((fp = fopen(PROC_FILE, "r")) == NULL) {
        printf("Error: Could not open /proc/stat\n");
        exit(1);
    }

    cpu_count = 0;
    while(fgets(line, sizeof(line), fp)!= NULL) {
        if(strstr(line, "cpu")) {
            cpu_count++;
        }
    }
    fclose(fp);

    if(cpu_count == 0) {
        printf("Error: Could not find CPU usage information\n");
        exit(1);
    }

    if((fp = fopen(PROC_FILE, "r")) == NULL) {
        printf("Error: Could not open /proc/stat\n");
        exit(1);
    }

    for(i = 0; i < cpu_count; i++) {
        if(fgets(line, sizeof(line), fp)!= NULL) {
            sscanf(line, "cpu%d %d %d %d %d", &i, &cpu_percentage[i], &cpu_percentage[i], &cpu_percentage[i], &cpu_percentage[i]);
        }
    }
    fclose(fp);

    total_cpu_percentage = 0.0;
    for(i = 0; i < cpu_count; i++) {
        total_cpu_percentage += cpu_percentage[i];
    }

    idle_cpu_percentage = 100.0 - total_cpu_percentage;

    printf("CPU Usage:\n");
    printf("Total: %.2f%%\n", total_cpu_percentage);
    printf("Idle: %.2f%%\n", idle_cpu_percentage);

    return 0;
}