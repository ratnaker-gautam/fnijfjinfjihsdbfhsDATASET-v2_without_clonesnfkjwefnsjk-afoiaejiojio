//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <string.h>
#include <time.h>

#define MAX_PROCESSES 100
#define CLEAR_SCREEN "\033[H\033[J"

struct ProcessInfo {
    int pid;
    char name[256];
    long ramUsage; // in kilobytes
};

void clearScreen() {
    printf(CLEAR_SCREEN);
}

void printHeader() {
    printf("===================================\n");
    printf("       RAM Usage Monitor           \n");
    printf("===================================\n");
    printf("PID     Name                       RAM Usage (KB)\n");
    printf("--------------------------------------------------\n");
}

void getProcessInfo(struct ProcessInfo *processes, int *count) {
    FILE *file = fopen("/proc/stat", "r");
    if (file == NULL) {
        perror("Could not open /proc/stat");
        exit(EXIT_FAILURE);
    }
    *count = 0;

    for (int i = 1; i < MAX_PROCESSES; i++) {
        char path[256];
        snprintf(path, sizeof(path), "/proc/%d/stat", i);
        FILE *procFile = fopen(path, "r");
        if (procFile == NULL) {
            continue; // process does not exist
        }

        int pid;
        char comm[256];
        char state;
        long ppid, pgrp, session, tty_nr, tpgid;
        unsigned long flags, minflt, cminflt, majflt, cmajflt;
        unsigned long utime, stime, cutime, cstime, priority, nice, itrealvalue;
        unsigned long starttime, vsize;
        long rss; // resident set size

        fscanf(procFile, "%d %s %c %ld %ld %ld %ld %ld %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu",
               &pid, comm, &state, &ppid, &pgrp, &session, &tty_nr, &tpgid, &flags,
               &minflt, &cminflt, &majflt, &cmajflt, &utime, &stime, &cutime, &cstime,
               &priority, &nice, &itrealvalue, &starttime, &vsize, &rss);

        // Fill the ProcessInfo struct
        processes[*count].pid = pid;
        strncpy(processes[*count].name, comm, sizeof(processes[*count].name));
        processes[*count].ramUsage = rss * getpagesize() / 1024; // converting pages to KB

        fclose(procFile);
        (*count)++;
    }

    fclose(file);
}

void printProcesses(const struct ProcessInfo *processes, int count) {
    for (int i = 0; i < count; i++) {
        printf("%-7d %-25s %ld\n", processes[i].pid, processes[i].name, processes[i].ramUsage);
    }
}

void monitorMemoryUsage() {
    struct ProcessInfo processes[MAX_PROCESSES];
    int processCount;
    while (1) {
        clearScreen();
        printHeader();
        getProcessInfo(processes, &processCount);
        printProcesses(processes, processCount);
        sleep(2);
    }
}

int main() {
    printf("Starting RAM Usage Monitor:\n");
    monitorMemoryUsage();

    return 0;
}