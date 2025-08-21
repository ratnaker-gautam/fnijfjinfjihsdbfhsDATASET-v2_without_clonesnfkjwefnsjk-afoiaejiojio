//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_CMD_LEN 1024

char shell_prompt[] = "$ ";

void do_shell()
{
    char cmd[MAX_CMD_LEN];
    char *argv[MAX_CMD_LEN];
    int i = 0;
    int status = 0;

    printf("%s", shell_prompt);
    fgets(cmd, MAX_CMD_LEN, stdin);

    // Tokenize the command
    argv[i] = strtok(cmd, " ");
    while (argv[i] != NULL)
    {
        i++;
        argv[i] = strtok(NULL, " ");
    }

    // Check if the command is valid
    if (fork() == 0)
    {
        // Child process
        if (execvp(argv[0], argv) < 0)
        {
            perror("Error executing command");
            exit(1);
        }
    }
    else
    {
        // Parent process
        wait(&status);
        printf("Exit status: %d\n", status);
    }
}

int main()
{
    while (1)
    {
        do_shell();
    }

    return 0;
}