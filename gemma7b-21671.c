//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

void usage()
{
    fprintf(stderr, "Usage: cpu_usage [options]\n");
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "-h: Show this help message\n");
    fprintf(stderr, "-c: Continuous mode\n");
    fprintf(stderr, "-t: Time interval (in seconds)\n");
    fprintf(stderr, "-b: Buffer size (in bytes)\n");
    exit(1);
}

int main(int argc, char *argv[])
{
    int c, t, b, continuous = 0, total_time = 0;
    char buffer[MAX_BUFFER_SIZE];
    FILE *fp;

    while ((c = getopt(argc, argv, "hc:t:b:")) != -1)
    {
        switch (c)
        {
            case 'h':
                usage();
            case 'c':
                continuous = 1;
            case 't':
                t = atoi(optarg);
            case 'b':
                b = atoi(optarg);
        }
    }

    if (t == 0)
    {
        fprintf(stderr, "Error: Time interval is required.\n");
        usage();
    }

    fp = fopen("/proc/stat", "r");
    if (fp == NULL)
    {
        fprintf(stderr, "Error: Unable to open /proc/stat file.\n");
        exit(1);
    }

    for (int i = 0; i < t; i++)
    {
        int user_time, sys_time, idle_time, total_time_prev = total_time;

        fscanf(fp, "%d %d %d", &user_time, &sys_time, &idle_time);
        total_time = user_time + sys_time + idle_time;

        buffer[0] = '\0';
        snprintf(buffer, MAX_BUFFER_SIZE - 1, "Time: %.2fs, CPU usage: %.2f%%", (double)i / t, (double)(total_time - total_time_prev) * 100.0 / total_time * 100.0);

        write(1, buffer, strlen(buffer));
        if (!continuous)
            sleep(1);
    }

    fclose(fp);

    return 0;
}