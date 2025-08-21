//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ARGS 10

int main(int argc, char **argv)
{
    char *args[MAX_ARGS];
    char *input = NULL;
    size_t input_size = 0;
    int status;

    while (1)
    {
        printf("shell> ");

        if (getline(&input, &input_size, stdin) == -1)
        {
            perror("getline");
            exit(EXIT_FAILURE);
        }

        // Parse the input into arguments
        int arg_count = 0;
        char *token = strtok(input, " ");
        while (token != NULL && arg_count < MAX_ARGS)
        {
            args[arg_count++] = token;
            token = strtok(NULL, " ");
        }
        args[arg_count] = NULL; // Null-terminate the array of arguments

        // Execute the command
        if (fork() == 0)
        {
            if (execvp(args[0], args) == -1)
            {
                perror("execvp");
                exit(EXIT_FAILURE);
            }
        }
        else
        {
            wait(&status);
        }
    }

    return 0;
}