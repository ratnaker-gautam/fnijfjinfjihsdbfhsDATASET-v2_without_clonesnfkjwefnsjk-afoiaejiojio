//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 100

typedef struct {
    int pid;
    char process_name[MAX_PROCESS_NAME];
    int ram_usage;
} Process;

int get_process_info(int pid, char *process_name, int *ram_usage) {
    FILE *file;
    char line[512];
    char *token;

    file = fopen("/proc/pid/stat", "r");
    if (file == NULL) {
        return -1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                *ram_usage = atoi(token + strlen("VmSize:"));
                strncpy(process_name, token + strlen("name="), MAX_PROCESS_NAME - 1);
                fclose(file);
                return 0;
            }
        }
    }

    fclose(file);
    return -1;
}

int main() {
    int i, j;
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    for (i = 1; i <= 10000; i++) {
        if (get_process_info(i, processes[num_processes].process_name, &processes[num_processes].ram_usage) == 0) {
            num_processes++;
        }
    }

    printf("Process ID\tProcess Name\tRAM Usage\n");
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d KB\n", processes[i].pid, processes[i].process_name, processes[i].ram_usage / 1024);
    }

    return 0;
}