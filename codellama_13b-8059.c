//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: Linus Torvalds
/*
 * Linux Torvalds style intrusion detection system
 *
 * This program is designed to detect and alert the system administrator
 * in the event of an intrusion attempt.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_INPUT_LEN 100
#define MAX_LOG_LEN 1000

int main(void)
{
    char input[MAX_INPUT_LEN];
    char log[MAX_LOG_LEN];
    int input_len;

    // Initialize the input buffer
    memset(input, 0, MAX_INPUT_LEN);

    // Initialize the log buffer
    memset(log, 0, MAX_LOG_LEN);

    // Loop until the input is valid
    while (1)
    {
        // Prompt the user for input
        printf("Enter a command: ");

        // Read the input from the user
        fgets(input, MAX_INPUT_LEN, stdin);

        // Check if the input is valid
        input_len = strlen(input);
        if (input_len > 0 && input[input_len - 1] == '\n')
        {
            // The input is valid, break the loop
            break;
        }

        // The input is not valid, continue the loop
        printf("Invalid input, try again\n");
    }

    // Check if the input is a valid command
    if (strcmp(input, "exit") == 0)
    {
        // The input is valid, exit the program
        exit(0);
    }
    else if (strcmp(input, "shutdown") == 0)
    {
        // The input is valid, shutdown the system
        system("shutdown -h now");
        exit(0);
    }
    else if (strcmp(input, "reboot") == 0)
    {
        // The input is valid, reboot the system
        system("reboot");
        exit(0);
    }
    else if (strcmp(input, "log") == 0)
    {
        // The input is valid, log the command
        sprintf(log, "Invalid command: %s\n", input);
        printf(log);
    }
    else
    {
        // The input is not valid, log the command
        sprintf(log, "Invalid command: %s\n", input);
        printf(log);
    }

    // The input is not valid, continue the loop
    printf("Invalid input, try again\n");
}