//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_PROCESS 256
#define BUFFER_SIZE 512

typedef struct {
    char name[BUFFER_SIZE];
    int pid;
    size_t memory; // in KB
} Process;

void parseProcessData(char *line, Process *process) {
    char *token = strtok(line, " ");
    int count = 0;

    while (token != NULL) {
        if (count == 0) {
            process->pid = atoi(token);
        } else if (count == 1) {
            strcpy(process->name, token);
        } else if (count == 5) {
            process->memory = atoi(token); // memory in KB
        }
        token = strtok(NULL, " ");
        count++;
    }
}

bool isRelevantProcess(const Process *process) {
    return strcmp(process->name, "") != 0 && 
           process->memory > 0 && 
           process->pid > 0;
}

void displayProcesses(Process processes[], int count) {
    printf("\n%-10s %-25s %-10s\n", "PID", "Process Name", "Memory (KB)");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        if (isRelevantProcess(&processes[i])) {
            printf("%-10d %-25s %-10zu\n", processes[i].pid, processes[i].name, processes[i].memory);
        }
    }
}

int main() {
    Process processes[MAX_PROCESS];
    char buffer[BUFFER_SIZE];
    FILE *fp;

    while (true) {
        printf("\n=================== RAM Usage Monitor ===================\n");
        memset(processes, 0, sizeof(processes));
        int process_count = 0;

        fp = popen("ps -eo pid,comm,rss", "r");
        if (fp == NULL) {
            perror("Failed to run command");
            exit(1);
        }

        // Skip the header line
        fgets(buffer, sizeof(buffer), fp);

        while (fgets(buffer, sizeof(buffer), fp) != NULL && process_count < MAX_PROCESS) {
            parseProcessData(buffer, &processes[process_count]);
            process_count++;
        }
        pclose(fp);

        displayProcesses(processes, process_count);

        printf("\nPress 'q' to quit or any other key to refresh...\n");
        char ch = getchar();
        getchar(); // absorb the newline after the character
        if (ch == 'q') {
            break;
        }
        sleep(2); // pause for 2 seconds before refreshing
    }

    printf("Exiting the RAM Usage Monitor. Farewell, memory traveler!\n");
    return 0;
}