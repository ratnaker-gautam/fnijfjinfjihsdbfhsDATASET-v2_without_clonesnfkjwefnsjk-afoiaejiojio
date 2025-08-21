//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *cmd_line;
    int cmd_line_length;

    printf("Welcome to the Interactive Shell!\n");

    while (1)
    {
        // Get the user input
        printf("$ ");
        cmd_line = fgets(buffer, MAX_BUFFER_SIZE, stdin);

        // Check if the user has entered the exit command
        if (strcmp(cmd_line, "exit") == 0)
        {
            printf("Goodbye!\n");
            exit(0);
        }

        // Split the command line into words
        char *words[MAX_BUFFER_SIZE];
        cmd_line_length = split_words(cmd_line, words);

        // Execute the command
        execute_command(words, cmd_line_length);
    }

    return 0;
}

int split_words(char *cmd_line, char **words)
{
    int i = 0;
    char *word = strtok(cmd_line, " ");

    while (word)
    {
        words[i++] = word;
        word = strtok(NULL, " ");
    }

    return i;
}

int execute_command(char **words, int num_words)
{
    // Check if the command is a built-in command
    if (is_builtin_command(words[0]))
    {
        // Execute the built-in command
        execute_builtin_command(words, num_words);
    }
    else
    {
        // Execute the external command
        execute_external_command(words, num_words);
    }

    return 0;
}

int is_builtin_command(char *command)
{
    // Check if the command is one of the built-in commands
    return (strcmp(command, "help") == 0) || (strcmp(command, "exit") == 0) || (strcmp(command, "version") == 0);
}

void execute_builtin_command(char **words, int num_words)
{
    // Execute the built-in command
    if (strcmp(words[0], "help") == 0)
    {
        print_help();
    }
    else if (strcmp(words[0], "exit") == 0)
    {
        exit(0);
    }
    else if (strcmp(words[0], "version") == 0)
    {
        print_version();
    }
}

void execute_external_command(char **words, int num_words)
{
    // Execute the external command
    system(words[0]);
}

void print_help()
{
    printf("Available commands:\n");
    printf("help\n");
    printf("exit\n");
    printf("version\n");
}

void print_version()
{
    printf("Shell version: 1.0\n");
}