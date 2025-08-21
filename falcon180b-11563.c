//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LEN 64

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int ram_usage;
} Process;

int compare_processes(const void *a, const void *b) {
    const Process *p1 = a;
    const Process *p2 = b;
    return p2->ram_usage - p1->ram_usage;
}

int main() {
    FILE *fp;
    char line[1024];
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    int i;

    if ((fp = fopen("/proc/self/status", "r")) == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    // Read the process name
    if (fgets(line, sizeof(line), fp) == NULL) {
        printf("Error: Could not read process name\n");
        fclose(fp);
        exit(1);
    }
    strtok(line, ":");
    strcpy(processes[num_processes].name, line);
    strcpy(processes[num_processes].name, "RAM Monitor");
    strcat(processes[num_processes].name, ": ");
    num_processes++;

    // Read the process ID
    if (fgets(line, sizeof(line), fp) == NULL) {
        printf("Error: Could not read process ID\n");
        fclose(fp);
        exit(1);
    }
    strtok(line, ":");
    processes[num_processes].pid = atoi(line);
    num_processes++;

    // Read the process RAM usage
    if (fgets(line, sizeof(line), fp) == NULL) {
        printf("Error: Could not read process RAM usage\n");
        fclose(fp);
        exit(1);
    }
    strtok(line, ":");
    processes[num_processes].ram_usage = atoi(line);
    num_processes++;

    fclose(fp);

    qsort(processes, num_processes, sizeof(Process), compare_processes);

    for (i = 0; i < num_processes; i++) {
        printf("%s %d %d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }

    return 0;
}