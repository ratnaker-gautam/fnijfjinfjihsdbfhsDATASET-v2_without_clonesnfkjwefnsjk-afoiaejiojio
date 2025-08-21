//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: Cryptic
#include <unistd.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEBUG 0

void crypt_cpu_usage(int pid)
{
    FILE *fp;
    char buff[1024];
    int lines = 0;
    long total_time = 0;
    long user_time = 0;
    long system_time = 0;
    char filename[256];

    sprintf(filename, "/proc/%d/stat", pid);

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return;
    }

    while (fgets(buff, 1024, fp) != NULL)
    {
        lines++;
        char *ptr = strstr(buff, "utime");
        if (ptr)
        {
            user_time = atoi(ptr + 6);
        }
        ptr = strstr(buff, "stime");
        if (ptr)
        {
            system_time = atoi(ptr + 6);
        }
    }

    fclose(fp);

    total_time = user_time + system_time;
    printf("CPU usage for PID %d:\n", pid);
    printf("  Total time: %ld ticks\n", total_time);
    printf("  User time: %ld ticks\n", user_time);
    printf("  System time: %ld ticks\n", system_time);
    printf("  CPU usage: %.2f%%\n", (double)total_time / (double)lines);
}

int main()
{
    crypt_cpu_usage(getpid());
    return 0;
}