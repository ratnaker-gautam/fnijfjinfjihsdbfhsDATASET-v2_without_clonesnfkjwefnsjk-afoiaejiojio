//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 1024
#define FIFO_FILE "myfifo"

int main() {
    int fd[2];
    char command[MAX_COMMAND_LENGTH];
    pid_t childpid;

    // create the FIFO
    if (mkfifo(FIFO_FILE, 0666) == -1) {
        perror("mkfifo");
        exit(1);
    }

    printf("FIFO created, waiting for input...\n");

    // open the FIFO for reading
    fd[0] = open(FIFO_FILE, O_RDONLY);
    if (fd[0] == -1) {
        perror("open");
        exit(1);
    }

    // loop to read commands from the FIFO and execute them
    while (1) {
        memset(command, 0, sizeof(command));
        ssize_t bytesread = read(fd[0], command, MAX_COMMAND_LENGTH);
        if (bytesread == 0) {
            printf("EOF reached, exiting...\n");
            break;
        } else if (bytesread == -1) {
            perror("read");
            exit(1);
        }

        // execute the command
        childpid = fork();
        if (childpid == 0) {
            // child process
            close(fd[0]);
            system(command);
            exit(0);
        } else if (childpid == -1) {
            perror("fork");
            exit(1);
        } else {
            // parent process
            close(fd[0]);
            waitpid(childpid, NULL, 0);
        }
    }

    close(fd[0]);
    unlink(FIFO_FILE);
    return 0;
}