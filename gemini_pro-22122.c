//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/sysinfo.h>

#define MAX_LINE_LEN 256
#define DELAY_SECS 1

int main()
{
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *p;
    int prev_idle_time = 0;
    int prev_total_time = 0;
    int idle_time = 0;
    int total_time = 0;
    float cpu_usage = 0.0;

    while (1)
    {
        fp = fopen("/proc/stat", "r");
        if (fp == NULL)
        {
            fprintf(stderr, "Error opening /proc/stat\n");
            return EXIT_FAILURE;
        }

        while (fgets(line, MAX_LINE_LEN, fp) != NULL)
        {
            if (strncmp(line, "cpu ", 4) == 0)
            {
                p = line + 5;
                while (*p == ' ')
                    p++;

                idle_time = 0;
                total_time = 0;
                while (*p != '\n')
                {
                    if (*p == ' ')
                    {
                        if (total_time == 0)
                        {
                            idle_time = atoi(p);
                        }
                        total_time += atoi(p);
                    }
                    p++;
                }

                break;
            }
        }

        fclose(fp);

        if (prev_idle_time != 0 && prev_total_time != 0)
        {
            cpu_usage = 100.0 * (float)(total_time - prev_total_time - (idle_time - prev_idle_time)) / (float)(total_time - prev_total_time);
            printf("CPU Usage: %.2f%%\n", cpu_usage);
        }

        prev_idle_time = idle_time;
        prev_total_time = total_time;

        sleep(DELAY_SECS);
    }

    return EXIT_SUCCESS;
}