//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

// structure to hold process information
typedef struct process {
    char name[20];
    int pid;
    int ram_usage;
} Process;

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;
    int total_ram_usage = 0;

    // initialize the process list
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = -1;
        processes[i].ram_usage = 0;
    }

    // continuously monitor the system for new processes
    while (1) {
        // get the current list of processes
        FILE *process_list;
        char command[50] = "ps -eo pid,comm,rss --sort=-rss";
        process_list = popen(command, "r");
        if (process_list == NULL) {
            printf("Error: could not open process list.\n");
            exit(1);
        }

        // parse the process list
        char line[100];
        while (fgets(line, sizeof(line), process_list)!= NULL) {
            // extract the process information
            int pid;
            char name[20];
            int ram_usage;
            sscanf(line, "%d %s %d", &pid, name, &ram_usage);

            // check if this process is already in the list
            int i;
            for (i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid) {
                    // update the RAM usage for this process
                    processes[i].ram_usage = ram_usage;
                    break;
                }
            }

            // if this process is not in the list, add it
            if (i == num_processes) {
                strcpy(processes[num_processes].name, name);
                processes[num_processes].pid = pid;
                processes[num_processes].ram_usage = ram_usage;
                num_processes++;
            }
        }

        // close the process list
        pclose(process_list);

        // print the current RAM usage
        printf("\nCurrent RAM usage:\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%s (%d): %d KB\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
        }

        // update the total RAM usage
        total_ram_usage = 0;
        for (int i = 0; i < num_processes; i++) {
            total_ram_usage += processes[i].ram_usage;
        }
        printf("\nTotal RAM usage: %d KB\n", total_ram_usage);

        // wait for one second before checking again
        sleep(1);
    }

    return 0;
}