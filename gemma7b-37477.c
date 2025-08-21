//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: imaginative
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_PROC_NUMBER 10

typedef struct ProcInfo {
    char name[256];
    int pid;
    int cpu_usage;
} ProcInfo;

ProcInfo proc_list[MAX_PROC_NUMBER];

void update_proc_info() {
    for (int i = 0; i < MAX_PROC_NUMBER; i++) {
        proc_list[i].cpu_usage = get_cpu_usage(proc_list[i].pid);
    }
}

int main() {
    int i = 0;
    char banner[] = "CPU Usage Monitor";

    // Initialize ProcInfo structure
    for (i = 0; i < MAX_PROC_NUMBER; i++) {
        proc_list[i].name[0] = '\0';
        proc_list[i].pid = -1;
        proc_list[i].cpu_usage = 0;
    }

    // Display banner
    printf("%s\n", banner);

    // Loop to monitor CPU usage
    while (1) {
        update_proc_info();

        // Print process information
        for (i = 0; i < MAX_PROC_NUMBER; i++) {
            if (proc_list[i].name[0] != '\0') {
                printf("Process: %s (PID: %d) - CPU Usage: %.2f%%\n", proc_list[i].name, proc_list[i].pid, proc_list[i].cpu_usage);
            }
        }

        sleep(1);
    }

    return 0;
}

int get_cpu_usage(int pid) {
    char cmd[256];
    sprintf(cmd, "ps -eo pcpu,pid | grep %d | awk 'awk \$1'", pid);
    FILE *fp = popen(cmd, "r");
    char line[256];
    int cpu_usage = 0;
    while (fgets(line, 256, fp) != NULL) {
        cpu_usage += atoi(line);
    }
    pclose(fp);
    return cpu_usage;
}