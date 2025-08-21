//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[20];
    int pid;
    int ram_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* name, int pid) {
    num_processes++;
    strcpy(processes[num_processes - 1].name, name);
    processes[num_processes - 1].pid = pid;
    processes[num_processes - 1].ram_usage = 0;
}

void update_ram_usage() {
    FILE* fp;
    char filename[50];
    sprintf(filename, "/proc/%d/statm", processes[0].pid);
    fp = fopen(filename, "r");
    if (fp!= NULL) {
        fscanf(fp, "%*d %*d %*d %*d %*d %d", &processes[0].ram_usage);
        fclose(fp);
    }
}

void print_processes() {
    for (int i = 0; i < num_processes; i++) {
        printf("%s (PID: %d) is using %d KB of RAM.\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    add_process("bash", 1234);
    add_process("ls", 5678);
    add_process("grep", 9012);

    while (1) {
        update_ram_usage();
        print_processes();
        sleep(5);
    }

    return 0;
}