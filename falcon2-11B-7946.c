//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t child_pid, status;
    int child_pipefd[2];
    
    pipe(child_pipefd);
    
    child_pid = fork();
    
    if (child_pid == -1) {
        fprintf(stderr, "Error creating child process\n");
        exit(1);
    } else if (child_pid == 0) {
        // Child process
        close(child_pipefd[0]);
        dup2(child_pipefd[1], 1);
        close(child_pipefd[1]);
        
        // Read input from parent process
        char input[1024];
        while (fgets(input, sizeof(input), stdin)) {
            write(child_pipefd[1], input, strlen(input));
        }
        
        // Send output to parent process
        close(child_pipefd[1]);
        dup2(child_pipefd[0], 1);
        close(child_pipefd[0]);
        
        execlp("cat", "cat", NULL);
    } else {
        // Parent process
        
        // Send input to child process
        write(child_pipefd[1], "Hello, World!\n", 13);
        
        // Read output from child process
        close(child_pipefd[1]);
        dup2(child_pipefd[0], 1);
        close(child_pipefd[0]);
        
        while (wait(&status)!= child_pid);
        
        printf("Child process terminated with status %d\n", WEXITSTATUS(status));
    }
    
    return 0;
}