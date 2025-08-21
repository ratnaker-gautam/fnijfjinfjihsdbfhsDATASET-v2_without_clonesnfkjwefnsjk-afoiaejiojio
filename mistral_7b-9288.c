//MISTRAL-7B DATASET v1.0 Category: System process viewer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PROCESSES 10

void print_processes(pid_t *pids, int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        pid_t pid = pids[i];
        int status;

        if (WIFEXITED(status = waitpid(pid, &status, 0))) {
            int exit_status = WEXITSTATUS(status);
            printf("Process ID %d has exited with status %d\n", pid, exit_status);
        } else {
            char cmd[128];
            snprintf(cmd, sizeof(cmd), "ps %d > temp.txt", pid);
            FILE *fp = popen(cmd, "r");

            if (fp != NULL) {
                char line[128];
                int count = 0;

                while (fgets(line, sizeof(line), fp) != NULL) {
                    if (strstr(line, "PPID") != NULL) {
                        int ppid_pos = strlen("PPID:") + 5;
                        int ppid_len = strcspn(line + ppid_pos, " ");
                        pid_t ppid = atoi(line + ppid_pos);
                        printf("Process ID %d is the parent of process ID %d\n", getpid(), ppid);
                        break;
                    }
                }

                pclose(fp);
            }
        }
    }
}

int main() {
    pid_t pids[MAX_PROCESSES];
    int num_processes = sysconf(_SC_OPEN_MAX);

    if (num_processes > MAX_PROCESSES) {
        printf("Error: Maximum number of processes to display exceeded\n");
        return 1;
    }

    int i;

    for (i = 0; i < num_processes; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("Error forking process");
            return 1;
        }

        if (pids[i] == 0) {
            // Child process
            execlp("/bin/ps", "ps", "-o", "pid,ppid", NULL);
            perror("Error executing ps command");
            return 1;
        }
    }

    print_processes(pids, num_processes);

    for (i = 0; i < num_processes; i++) {
        wait(NULL);
    }

    return 0;
}