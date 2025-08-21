//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINE_LEN 1024

int main(int argc, char *argv[])
{
    // Check for valid arguments
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <boot_time_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open the boot time file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        perror("Error opening boot time file");
        exit(EXIT_FAILURE);
    }

    // Read the boot time file into a buffer
    char buffer[MAX_LINE_LEN];
    while (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        // Process each line of the boot time file
        char *line = strtok(buffer, "\t");
        if (line == NULL)
        {
            continue;
        }

        // Get the boot time and process name
        unsigned long boot_time = atoi(line);
        line = strtok(NULL, "\t");
        if (line == NULL)
        {
            continue;
        }
        char *process_name = line;

        // Trim leading and trailing whitespace from the process name
        while (*process_name == ' ')
        {
            process_name++;
        }
        while (strlen(process_name) > 0 && process_name[strlen(process_name) - 1] == ' ')
        {
            process_name[strlen(process_name) - 1] = '\0';
        }

        // Print the boot time and process name
        printf("%lu ms: %s\n", boot_time, process_name);
    }

    // Close the boot time file
    fclose(fp);

    return EXIT_SUCCESS;
}