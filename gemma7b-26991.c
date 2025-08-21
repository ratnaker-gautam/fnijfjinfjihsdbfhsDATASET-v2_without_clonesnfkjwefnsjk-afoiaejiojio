//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <fcntl.h>

int main()
{
    char input[1024] = "";
    int input_length = 0;

    printf("Welcome to the Interactive Sand Box!\n");
    printf("Please enter your command: ");

    // Get the user input
    getline(stdin, input, 1024);

    // Sanitize the input
    input_length = remove_special_characters(input);

    // Execute the command
    execute_command(input, input_length);

    return 0;
}

int remove_special_characters(char *input)
{
    int i = 0;
    int input_length = strlen(input);

    for (i = 0; i < input_length; i++)
    {
        if (input[i] < 32 || input[i] > 126)
        {
            input[i] = 0;
        }
    }

    return strlen(input);
}

void execute_command(char *input, int input_length)
{
    char *command = malloc(input_length + 1);
    memcpy(command, input, input_length);
    command[input_length] = 0;

    system(command);

    free(command);
}