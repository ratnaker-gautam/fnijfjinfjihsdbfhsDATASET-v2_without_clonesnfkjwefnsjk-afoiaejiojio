//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() {
    int proc_fd, num_procs, i;
    char proc_name[256], proc_state[256];

    // Open the /proc directory
    proc_fd = open("/proc", O_RDONLY);
    if (proc_fd == -1) {
        perror("open");
        exit(1);
    }

    // Get the number of processes
    num_procs = 0;
    while (readdir(proc_fd) != NULL) {
        num_procs++;
    }

    // Seek to the beginning of the directory
    lseek(proc_fd, 0, SEEK_SET);

    // Print the process table header
    printf("-------------------------------------------------------------------------------\n");
    printf("| PID | Name | State | PPID | UID | GID | RSS | VSZ |\n");
    printf("-------------------------------------------------------------------------------\n");

    // Read each process entry
    for (i = 0; i < num_procs; i++) {
        // Get the process name
        if (readlink(proc_name, "/proc/self/exe", sizeof(proc_name)) == -1) {
            perror("readlink");
            continue;
        }

        // Get the process state
        if (readlink(proc_state, "/proc/self/stat", sizeof(proc_state)) == -1) {
            perror("readlink");
            continue;
        }

        // Parse the process state
        char *state = strtok(proc_state, " ()");
        if (state == NULL) {
            continue;
        }

        // Parse and print the PID
        char *pid = strtok(NULL, " ");
        if (pid == NULL) {
            continue;
        }
        printf("| %s | ", pid);

        // Parse and print the process name
        char *name = strrchr(proc_name, '/');
        if (name == NULL) {
            name = proc_name;
        } else {
            name++;
        }
        printf("%s | ", name);

        // Parse and print the process state
        printf("%s | ", state);

        // Parse and print the PPID
        char *ppid = strtok(NULL, " ");
        if (ppid == NULL) {
            continue;
        }
        printf("%s | ", ppid);

        // Parse and print the UID
        char *uid = strtok(NULL, " ");
        if (uid == NULL) {
            continue;
        }
        printf("%s | ", uid);

        // Parse and print the GID
        char *gid = strtok(NULL, " ");
        if (gid == NULL) {
            continue;
        }
        printf("%s | ", gid);

        // Parse and print the RSS
        char *rss = strtok(NULL, " ");
        if (rss == NULL) {
            continue;
        }
        printf("%s | ", rss);

        // Parse and print the VSZ
        char *vsz = strtok(NULL, " ");
        if (vsz == NULL) {
            continue;
        }
        printf("%s |\n", vsz);
    }

    // Close the /proc directory
    close(proc_fd);

    return 0;
}