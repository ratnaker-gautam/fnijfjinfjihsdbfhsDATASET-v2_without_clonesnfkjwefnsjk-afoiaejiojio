//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 256

void romeoProcess(int write_fd) {
    char *messages[] = {
        "Romeo: O, Juliet, my heart doth flutter!",
        "Romeo: Thou art the light of my life.",
        "Romeo: What light through yonder window breaks?",
        "Romeo: My love for thee transcends the stars.",
        "Romeo: Fluttering hearts shall never part!"
    };

    for (int i = 0; i < 5; i++) {
        write(write_fd, messages[i], strlen(messages[i]) + 1);
        sleep(1); // Romeo waits briefly before sending the next message
    }

    close(write_fd);
}

void julietProcess(int read_fd) {
    char buffer[BUFFER_SIZE];

    while (read(read_fd, buffer, BUFFER_SIZE) > 0) {
        printf("%s\n", buffer);
        sleep(1); // Juliet takes a moment to respond after reading
        if (strstr(buffer, "heart") != NULL) {
            printf("Juliet: O Romeo, my heart doth flutter too!\n");
        }
    }

    close(read_fd);
}

int main() {
    int pipefd[2];
    pid_t pid;

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid = fork();
    
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child Process - Juliet
        close(pipefd[1]); // Close unused write end
        julietProcess(pipefd[0]); // Call Juliet's function
    } else {
        // Parent Process - Romeo
        close(pipefd[0]); // Close unused read end
        romeoProcess(pipefd[1]); // Call Romeo's function
        wait(NULL); // Wait for Juliet's process to finish
    }

    return 0;
}