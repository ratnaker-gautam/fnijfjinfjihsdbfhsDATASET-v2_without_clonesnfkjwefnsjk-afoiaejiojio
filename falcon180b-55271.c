//Falcon-180B DATASET v1.0 Category: System administration ; Style: complex
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<errno.h>

#define MAX_COMMAND_LENGTH 1024
#define DELIM " \t\r\n\a"

int main(int argc, char **argv)
{
    pid_t childpid;
    int status;
    char *args[MAX_COMMAND_LENGTH];
    char *input_buffer = NULL;
    size_t input_buffer_size = 0;

    if(argc < 2)
    {
        fprintf(stderr, "Usage: %s command\n", argv[0]);
        exit(1);
    }

    input_buffer = malloc(MAX_COMMAND_LENGTH);
    if(input_buffer == NULL)
    {
        fprintf(stderr, "Error: Failed to allocate memory\n");
        exit(1);
    }

    input_buffer_size = read(0, input_buffer, MAX_COMMAND_LENGTH);
    if(input_buffer_size <= 0)
    {
        fprintf(stderr, "Error: Failed to read input\n");
        exit(1);
    }

    input_buffer[input_buffer_size - 1] = '\0';

    args[0] = strtok(input_buffer, DELIM);
    for(int i = 1; i < MAX_COMMAND_LENGTH; i++)
    {
        args[i] = strtok(NULL, DELIM);
    }

    switch(fork())
    {
        case -1:
            fprintf(stderr, "Error: Failed to fork\n");
            exit(1);

        case 0:
            execvp(args[0], args);
            fprintf(stderr, "Error: Failed to execute command\n");
            exit(1);

        default:
            waitpid(childpid, &status, 0);
            exit(status);
    }

    return 0;
}