//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 10
#define MIN_SLEEP_TIME 1
#define MAX_SLEEP_TIME 10

int main() {
    int num_processes = 0;
    int sleep_time = MIN_SLEEP_TIME;
    int process_ids[MAX_PROCESSES];
    int status;

    // Create a minimum of 1 process
    pid_t process_id = fork();
    if (process_id == -1) {
        perror("fork");
        exit(1);
    } else if (process_id == 0) {
        // Child process
        printf("Child process %d started\n", getpid());
        sleep(sleep_time);
        printf("Child process %d ended\n", getpid());
        exit(0);
    } else {
        // Parent process
        process_ids[num_processes] = process_id;
        num_processes++;

        // Create additional processes
        while (num_processes < MAX_PROCESSES) {
            process_id = fork();
            if (process_id == -1) {
                perror("fork");
                exit(1);
            } else if (process_id == 0) {
                // Child process
                printf("Child process %d started\n", getpid());
                sleep(sleep_time);
                printf("Child process %d ended\n", getpid());
                exit(0);
            } else {
                // Parent process
                process_ids[num_processes] = process_id;
                num_processes++;
            }
        }

        // Wait for all processes to end
        for (int i = 0; i < num_processes; i++) {
            waitpid(process_ids[i], &status, WUNTRACED);
            printf("Process %d ended with status %d\n", process_ids[i], WEXITSTATUS(status));
        }
    }

    return 0;
}