//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Get the list of processes running on the system
    FILE *fp = fopen("/proc/stat", "r");
    if (fp == NULL)
    {
        perror("Error opening /proc/stat");
        return EXIT_FAILURE;
    }

    // Read the file into a buffer
    char buffer[1024];
    fread(buffer, 1, sizeof(buffer), fp);

    // Close the file
    fclose(fp);

    // Parse the buffer and extract the process information
    char *line = strtok(buffer, "\n");
    while (line != NULL)
    {
        // Skip the first line (which contains the overall system statistics)
        if (strstr(line, "cpu"))
        {
            line = strtok(NULL, "\n");
            continue;
        }

        // Parse the process information
        char *pid = strtok(line, " ");
        char *name = strtok(NULL, " ");
        char *state = strtok(NULL, " ");
        char *cpu_time = strtok(NULL, " ");
        char *memory = strtok(NULL, " ");

        // Print the process information in a happy style
        printf("========================================\n");
        printf("Process ID: %s\n", pid);
        printf("Process Name: %s\n", name);
        printf("Process State: %s\n", state);
        printf("CPU Time: %s\n", cpu_time);
        printf("Memory: %s\n", memory);
        printf("========================================\n");

        // Get the next line
        line = strtok(NULL, "\n");
    }

    return EXIT_SUCCESS;
}