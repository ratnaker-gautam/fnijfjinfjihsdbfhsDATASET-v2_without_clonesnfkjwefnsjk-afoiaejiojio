//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 1024

// Function prototypes
void execute_command(char *command);
pid_t fork_process(void);
void handle_signal(int signum);

int main(void)
{
    char input_buffer[MAX_COMMAND_LENGTH];
    pid_t child_pid;

    printf("Enter commands to execute. Type 'exit' to terminate.\n");

    while (fgets(input_buffer, MAX_COMMAND_LENGTH, stdin)!= NULL)
    {
        if (strcmp(input_buffer, "exit") == 0)
        {
            break;
        }

        child_pid = fork_process();

        if (child_pid == 0)
        {
            execute_command(input_buffer);
            exit(EXIT_SUCCESS);
        }
        else if (child_pid < 0)
        {
            printf("Failed to create child process.\n");
        }
        else
        {
            waitpid(child_pid, NULL, 0);
        }
    }

    return 0;
}

pid_t fork_process(void)
{
    pid_t pid;

    pid = fork();

    if (pid == -1)
    {
        printf("Failed to fork process.\n");
        exit(EXIT_FAILURE);
    }
    else if (pid == 0)
    {
        signal(SIGINT, handle_signal);
    }

    return pid;
}

void handle_signal(int signum)
{
    printf("Received signal %d.\n", signum);
    exit(EXIT_SUCCESS);
}

void execute_command(char *command)
{
    char *args[MAX_COMMAND_LENGTH / 2];
    int argc;
    pid_t pid;
    int status;

    argc = 0;
    args[argc] = strtok(command, " ");

    while (args[argc]!= NULL)
    {
        argc++;
        args[argc] = strtok(NULL, " ");
    }

    pid = fork();

    if (pid == 0)
    {
        execvp(args[0], args);

        perror("Failed to execute command");
        exit(EXIT_FAILURE);
    }
    else if (pid < 0)
    {
        printf("Failed to create child process.\n");
    }
    else
    {
        waitpid(pid, &status, 0);
    }
}