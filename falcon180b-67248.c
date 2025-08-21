//Falcon-180B DATASET v1.0 Category: Error handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Global variables */
char input_buffer[1024];
int input_index = 0;

/* Function prototypes */
void read_input(void);
int is_valid_input(void);
void execute_command(char *command);

/* Main function */
int main(void)
{
    printf("Welcome to the Retro Error Handler!\n");

    while (1)
    {
        printf("> ");
        read_input();

        if (is_valid_input())
        {
            execute_command(input_buffer);
        }

        memset(input_buffer, 0, sizeof(input_buffer));
        input_index = 0;
    }

    return 0;
}

/* Read input from user */
void read_input(void)
{
    char c;

    while ((c = getchar())!= '\n')
    {
        if (input_index >= sizeof(input_buffer) - 1)
        {
            printf("Error: Input too long.\n");
            exit(1);
        }

        input_buffer[input_index++] = c;
    }

    input_buffer[input_index] = '\0';
}

/* Check if input is valid */
int is_valid_input(void)
{
    if (input_index == 0)
    {
        return 0;
    }

    return 1;
}

/* Execute command */
void execute_command(char *command)
{
    if (strcmp(command, "EXIT") == 0)
    {
        printf("Exiting program...\n");
        exit(0);
    }
    else if (strcmp(command, "HELP") == 0)
    {
        printf("Available commands:\n");
        printf("- EXIT: Exit the program.\n");
        printf("- HELP: Display this help message.\n");
    }
    else
    {
        printf("Error: Invalid command.\n");
    }
}