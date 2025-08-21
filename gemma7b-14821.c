//Gemma-7B DATASET v1.0 Category: System process viewer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <sys/sysinfo.h>
#include <unistd.h>

#define MAX_PROCESS_NUM 1024

typedef struct ProcessInfo {
    char name[256];
    int pid;
    long memory_usage;
    long cpu_usage;
} ProcessInfo;

ProcessInfo process_info[MAX_PROCESS_NUM];

void get_process_info() {
    int i = 0;
    for (i = 0; i < MAX_PROCESS_NUM; i++) {
        process_info[i].pid = getpid();
        process_info[i].name[0] = '\0';
        process_info[i].memory_usage = 0;
        process_info[i].cpu_usage = 0;
    }

    FILE *fp = popen("ps aux", "r");
    if (fp) {
        char line[256];
        while (fgets(line, 256, fp) != NULL) {
            char *fields = strtok(line, " ");
            int j = 0;
            for (j = 0; fields[j] != NULL; j++) {
                if (j == 2) {
                    strcpy(process_info[i].name, fields[j]);
                } else if (j == 4) {
                    process_info[i].memory_usage = atoi(fields[j]);
                } else if (j == 5) {
                    process_info[i].cpu_usage = atoi(fields[j]);
                }
            }
            i++;
        }
        pclose(fp);
    }
}

int main() {
    get_process_info();

    int i = 0;
    for (i = 0; process_info[i].name[0] != '\0'; i++) {
        printf("%s (PID: %d) - Memory: %.2f MB, CPU: %.2f%% \n", process_info[i].name, process_info[i].pid, process_info[i].memory_usage / 1024.0, process_info[i].cpu_usage);
    }

    return 0;
}