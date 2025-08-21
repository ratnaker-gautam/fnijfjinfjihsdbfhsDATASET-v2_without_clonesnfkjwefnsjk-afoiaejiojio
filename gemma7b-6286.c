//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

void main()
{
    FILE *fp;
    char filename[] = "/proc/stat";
    char line[1024];
    char cpu_usage[64];
    int i, j, k;
    time_t start_time, end_time;
    double total_time, cpu_usage_percentage;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Get the current time
    start_time = time(NULL);

    // Read the CPU usage line from the file
    fgets(line, 1024, fp);

    // Extract the CPU usage percentage from the line
    sscanf(line, "cpu %s", cpu_usage);

    // Convert the CPU usage percentage to a decimal number
    cpu_usage_percentage = atof(cpu_usage) / 100.0;

    // Calculate the end time and total time
    end_time = time(NULL);
    total_time = end_time - start_time;

    // Print the CPU usage percentage
    printf("CPU usage percentage: %.2f%%", cpu_usage_percentage * 100);

    // Calculate the CPU usage percentage over time
    for (i = 0; i < 10; i++)
    {
        fgets(line, 1024, fp);
        sscanf(line, "cpu %s", cpu_usage);
        cpu_usage_percentage = atof(cpu_usage) / 100.0;
        printf(", %.2f%%", cpu_usage_percentage * 100);
    }

    fclose(fp);

    return 0;
}