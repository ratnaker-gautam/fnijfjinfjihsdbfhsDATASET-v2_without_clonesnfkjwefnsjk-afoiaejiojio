//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>
#include <time.h>

typedef struct {
    char name[20];
    int cpu_usage;
} process_t;

int main() {
    int num_processes = 0;
    process_t processes[100];
    FILE *fp;
    char line[1024];
    char *token;
    int i;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: Unable to open /proc/stat.\n");
        exit(1);
    }

    fgets(line, 1024, fp); // skip first line
    while (fgets(line, 1024, fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (strcmp(token, "cpu") == 0) {
                num_processes++;
                strcpy(processes[num_processes - 1].name, "");
                processes[num_processes - 1].cpu_usage = 0;
            } else if (strcmp(token, "user") == 0 || strcmp(token, "nice") == 0 || strcmp(token, "system") == 0 || strcmp(token, "idle") == 0) {
                strcat(processes[num_processes - 1].name, token);
                strcat(processes[num_processes - 1].name, " ");
            }
            token = strtok(NULL, " ");
        }
    }
    fclose(fp);

    for (i = 0; i < num_processes; i++) {
        strcat(processes[i].name, "cpu_usage");
        strcat(processes[i].name, " ");
        sprintf(processes[i].name + strlen(processes[i].name), "%d", processes[i].cpu_usage);
    }

    printf("Process Name\tCPU Usage\n");
    for (i = 0; i < num_processes; i++) {
        printf("%s\t\t%s\n", processes[i].name, processes[i].name + strlen(processes[i].name) - 1);
    }

    return 0;
}