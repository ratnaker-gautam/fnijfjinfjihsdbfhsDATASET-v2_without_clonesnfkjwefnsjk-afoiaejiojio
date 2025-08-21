//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: energetic
#include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/wait.h>
    #include <string.h>
    #include <signal.h>

    #define BUFFER_SIZE 1024
    #define MESSAGE_SIZE 100

    void handle_sigusr1(int sig) {
        printf("Received SIGUSR1\n");
    }

    void handle_sigusr2(int sig) {
        printf("Received SIGUSR2\n");
    }

    int main(void) {
        int parent_pid = getpid();
        int child_pid = fork();

        if (child_pid == 0) {
            // Child process
            signal(SIGUSR1, handle_sigusr1);
            signal(SIGUSR2, handle_sigusr2);

            while (1) {
                sleep(1);
                printf("Child: Sending SIGUSR1 to parent\n");
                kill(parent_pid, SIGUSR1);

                sleep(1);
                printf("Child: Sending SIGUSR2 to parent\n");
                kill(parent_pid, SIGUSR2);
            }
        } else {
            // Parent process
            while (1) {
                sleep(1);
                printf("Parent: Sending SIGUSR1 to child\n");
                kill(child_pid, SIGUSR1);

                sleep(1);
                printf("Parent: Sending SIGUSR2 to child\n");
                kill(child_pid, SIGUSR2);
            }
        }

        return 0;
    }