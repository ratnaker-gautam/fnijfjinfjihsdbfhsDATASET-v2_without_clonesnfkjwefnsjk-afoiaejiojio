//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    int pid;
    int priority;
} process_t;

int compare_processes(const void *a, const void *b) {
    return (*(process_t *)a).priority - (*(process_t *)b).priority;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *filename = "/proc/stat";
    int num_processes = 0;
    process_t *processes = NULL;

    if ((fp = fopen(filename, "r")) == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (strncmp(line, "cpu", 3) == 0) {
            num_processes++;
        }
    }

    rewind(fp);
    processes = malloc(num_processes * sizeof(process_t));

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (strncmp(line, "cpu", 3) == 0) {
            char *token = strtok(line, " ");
            char *process_name = token;
            int pid = atoi(strtok(NULL, " "));

            processes[num_processes - 1].name = strdup(process_name);
            processes[num_processes - 1].pid = pid;
            processes[num_processes - 1].priority = atoi(strtok(NULL, " "));
        }
    }

    fclose(fp);

    qsort(processes, num_processes, sizeof(process_t), compare_processes);

    for (int i = 0; i < num_processes; i++) {
        printf("%s (PID: %d, Priority: %d)\n", processes[i].name, processes[i].pid, processes[i].priority);
    }

    free(processes);

    return 0;
}