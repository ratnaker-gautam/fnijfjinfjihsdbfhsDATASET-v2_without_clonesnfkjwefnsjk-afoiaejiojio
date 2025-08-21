//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *cmd_line;
    int cmd_line_length;

    // Loop until the user enters "exit"
    while (1)
    {
        // Print the prompt
        printf("$ ");

        // Get the user input
        cmd_line = fgets(buffer, MAX_BUFFER_SIZE, stdin);

        // Check if the user has entered "exit"
        if (strcmp(cmd_line, "exit") == 0)
        {
            break;
        }

        // Split the command line into words
        char *words[MAX_BUFFER_SIZE];
        cmd_line_length = split_line(cmd_line, words);

        // Execute the command
        execute_command(words, cmd_line_length);
    }

    return 0;
}

int split_line(char *line, char **words)
{
    int i = 0;
    char *word = strtok(line, " ");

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
    if (is_built_in_command(words[0]))
    {
        // Execute the built-in command
        execute_built_in_command(words, num_words);
    }
    else
    {
        // Execute the external command
        execvp(words[0], words);
    }

    return 0;
}

int is_built_in_command(char *command)
{
    // Check if the command is one of the built-in commands
    return (strcmp(command, "exit") == 0) ||
           (strcmp(command, "help") == 0);
}

int execute_built_in_command(char **words, int num_words)
{
    // Handle the built-in command
    if (strcmp(words[0], "exit") == 0)
    {
        exit(0);
    }
    else if (strcmp(words[0], "help") == 0)
    {
        print_help();
    }

    return 0;
}

void print_help()
{
    // Print a list of built-in commands
    printf("Built-in commands:\n");
    printf("  exit: Exit the shell.\n");
    printf("  help: Print this help message.\n");
}