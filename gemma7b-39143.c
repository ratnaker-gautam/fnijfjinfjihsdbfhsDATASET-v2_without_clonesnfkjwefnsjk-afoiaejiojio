//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_CPU_USAGE 100

int main()
{
    int cpu_usage = 0;
    char buffer[256];

    while (1)
    {
        // Calculate CPU usage
        cpu_usage = get_cpu_usage();

        // Update the buffer
        snprintf(buffer, sizeof(buffer), "CPU usage: %d%%", cpu_usage);

        // Print the buffer
        write(1, buffer, strlen(buffer));

        // Sleep for a while
        sleep(1);
    }
}

int get_cpu_usage()
{
    FILE *fp;
    int lines_read = 0;
    char line[256];

    fp = fopen("/proc/stat", "r");
    if (fp)
    {
        while (fgets(line, sizeof(line), fp) != NULL)
        {
            lines_read++;

            // Extract the CPU usage percentage
            int usage = atoi(line) / MAX_CPU_USAGE;

            // Return the CPU usage percentage
            return usage;
        }

        fclose(fp);
    }

    return -1;
}