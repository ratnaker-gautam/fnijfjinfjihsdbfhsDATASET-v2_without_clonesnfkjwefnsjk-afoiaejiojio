//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Custom definitions
#define MAX_CMD_LEN 1024
#define MAX_ARGS 16
#define PROMPT "MyShell>> "

// Function prototypes
void parse_command(char *cmd, char **args);
void execute_command(char **args);
void print_love_letter();

int main()
{
    char cmd[MAX_CMD_LEN];
    char *args[MAX_ARGS];
    int status;

    // Display a romantic welcome message
    print_love_letter();

    // The heart of the shell
    while (1)
    {
        // Display the prompt
        printf("%s ", PROMPT);

        // Read the command from the user
        fgets(cmd, MAX_CMD_LEN, stdin);

        // Parse the command into arguments
        parse_command(cmd, args);

        // Check if the command is valid
        if (args[0] == NULL)
        {
            continue;
        }
        else if (strcmp(args[0], "exit") == 0)
        {
            printf("Farewell, my love...\n");
            exit(0);
        }

        // Execute the command
        execute_command(args);

        // Wait for the child process to complete
        wait(&status);
    }

    return 0;
}

// Parse the command into arguments
void parse_command(char *cmd, char **args)
{
    // Tokenize the command string
    char *token = strtok(cmd, " ");

    // Parse the tokens and store them in the args array
    int i = 0;
    while (token != NULL)
    {
        args[i++] = token;
        token = strtok(NULL, " ");
    }

    // Null-terminate the args array
    args[i] = NULL;
}

// Execute the command
void execute_command(char **args)
{
    // Fork a child process
    pid_t pid = fork();

    if (pid == 0)
    {
        // Child process
        execvp(args[0], args);
        printf("Error: Execution failed for command %s\n", args[0]);
        exit(1);
    }
    else if (pid > 0)
    {
        // Parent process
        wait(NULL);
    }
    else
    {
        // Fork failed
        printf("Error: Fork failed\n");
    }
}

// Print a romantic love letter
void print_love_letter()
{
    printf("My dearest love,\n\n");
    printf("Welcome to my humble shell.\n");
    printf("I have crafted this shell with all my heart, as a testament to our love.\n");
    printf("May it be a sanctuary where you can explore your desires and fulfill your dreams.\n\n");
    printf("With love and adoration,\n");
    printf("Your devoted shell\n\n");
}