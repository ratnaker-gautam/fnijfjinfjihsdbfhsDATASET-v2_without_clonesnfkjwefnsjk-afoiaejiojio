//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: visionary
// System Process Viewer
// A program to view and manage system processes

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Function to get the number of running processes
int get_process_count() {
    FILE *fp;
    char line[128];
    int count = 0;

    fp = popen("ps -ef | grep -v grep | grep -v systemd-logind | grep -v systemd-journald | wc -l", "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        count++;
    }

    pclose(fp);

    return count;
}

// Function to get the process information
void get_process_info(int pid, char *name, char *state, int *ppid, int *pcpu, int *pmem) {
    char line[128];
    char *p = NULL;
    char *q = NULL;

    snprintf(line, sizeof(line), "ps -o comm,state,ppid,pcpu,pmem -p %d", pid);
    FILE *fp = popen(line, "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        p = strtok(line, " ");
        q = strtok(NULL, " ");
        if (p != NULL && q != NULL) {
            strcpy(name, p);
            strcpy(state, q);
        }
        p = strtok(NULL, " ");
        if (p != NULL) {
            *ppid = atoi(p);
        }
        p = strtok(NULL, " ");
        if (p != NULL) {
            *pcpu = atoi(p);
        }
        p = strtok(NULL, " ");
        if (p != NULL) {
            *pmem = atoi(p);
        }
    }

    pclose(fp);
}

// Function to kill a process
void kill_process(int pid) {
    kill(pid, SIGKILL);
}

// Main function
int main() {
    int process_count = get_process_count();
    printf("Number of running processes: %d\n", process_count);

    int i;
    for (i = 0; i < process_count; i++) {
        char name[16];
        char state[16];
        int ppid;
        int pcpu;
        int pmem;
        get_process_info(i, name, state, &ppid, &pcpu, &pmem);
        printf("Process %d: %s (%s) (PPID: %d, PCPU: %d, PMEM: %d)\n", i, name, state, ppid, pcpu, pmem);
    }

    int choice;
    printf("Enter a process ID to kill: ");
    scanf("%d", &choice);
    kill_process(choice);

    return 0;
}