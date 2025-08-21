//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define DELIM " "

// Function to split a string into an array of strings based on a delimiter
void split_string(char* str, char delim, char* result[])
{
    char* token = strtok(str, delim);
    int count = 0;
    while(token!= NULL)
    {
        result[count] = token;
        count++;
        token = strtok(NULL, delim);
    }
    result[count] = NULL;
}

// Function to execute a command
void execute_command(char* command)
{
    pid_t pid;
    int status;

    // Fork a new process
    pid = fork();

    // Check if fork was successful
    if(pid == -1)
    {
        printf("Error forking process\n");
        return;
    }
    else if(pid == 0)
    {
        // Child process
        execlp(command, command, NULL);
        exit(1);
    }
    else
    {
        // Parent process
        waitpid(pid, &status, 0);
    }
}

// Function to handle input from user
void handle_input(char* input)
{
    char* command = NULL;
    char* arguments[MAX_ARGUMENTS];

    // Split input into command and arguments
    split_string(input, DELIM, arguments);

    // Check if command is empty
    if(arguments[0] == NULL || arguments[0][0] == '\0')
    {
        printf("Error: Empty command\n");
        return;
    }

    // Set command to first argument
    command = arguments[0];

    // Execute command
    execute_command(command);
}

// Main function
int main()
{
    char input[MAX_COMMAND_LENGTH];
    printf("Welcome to the Post-Apocalyptic Shell\n");

    while(1)
    {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Handle input
        handle_input(input);
    }

    return 0;
}