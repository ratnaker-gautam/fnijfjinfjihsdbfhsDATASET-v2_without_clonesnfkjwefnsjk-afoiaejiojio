//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

#define SAMPLE_INTERVAL 1

int main()
{
    FILE *fp;
    char filename[] = "cpu_usage.txt";
    int i, j, k, total_usage = 0, samples = 0;
    struct stat sb;
    clock_t start_time, end_time, total_time;

    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    while (samples < 10)
    {
        start_time = clock();
        for (i = 0; i < 1000; i++)
        {
            for (j = 0; j < 1000; j++)
            {
                for (k = 0; k < 1000; k++)
                {
                    total_usage++;
                }
            }
        }
        end_time = clock();
        total_time = end_time - start_time;

        fprintf(fp, "Sample %d: CPU usage = %.2f%%\n", samples, (double)total_usage / (double)total_time);

        samples++;
        total_usage = 0;
        sleep(SAMPLE_INTERVAL);
    }

    fclose(fp);

    return 0;
}