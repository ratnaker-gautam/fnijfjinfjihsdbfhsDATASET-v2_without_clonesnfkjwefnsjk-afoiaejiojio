//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024

int main()
{
    char *filename = "boot.log";
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    int count = 0;
    int total_time = 0;
    int max_time = 0;
    int min_time = 999999;
    int avg_time = 0;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL)
    {
        token = strtok(line, " ");
        if (token!= NULL)
        {
            total_time += atoi(token);
            count++;
        }
    }

    if (count > 0)
    {
        avg_time = total_time / count;
        printf("Average boot time: %d\n", avg_time);
    }

    rewind(fp);
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL)
    {
        token = strtok(line, " ");
        if (token!= NULL)
        {
            int time = atoi(token);
            if (time > max_time)
            {
                max_time = time;
            }
            if (time < min_time)
            {
                min_time = time;
            }
        }
    }

    printf("Max boot time: %d\n", max_time);
    printf("Min boot time: %d\n", min_time);

    fclose(fp);
    return 0;
}