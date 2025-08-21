//Gemma-7B DATASET v1.0 Category: RAM usage monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

#define RAM_SIZE 16

int main()
{
    int ram_usage = 0;
    FILE *fp;
    char filename[256];

    sprintf(filename, "/proc/meminfo");

    fp = fopen(filename, "r");

    if (fp)
    {
        char line[1024];
        char *p;

        fgets(line, 1024, fp);

        p = strstr(line, "MemTotal:");

        if (p)
        {
            char *q = strstr(p, "KB");

            ram_usage = atoi(q) * 1024;
        }

        fclose(fp);
    }

    printf("RAM usage: %d KB\n", ram_usage);

    while (1)
    {
        sleep(1);
        ram_usage = 0;

        fp = fopen(filename, "r");

        if (fp)
        {
            char line[1024];
            char *p;

            fgets(line, 1024, fp);

            p = strstr(line, "MemTotal:");

            if (p)
            {
                char *q = strstr(p, "KB");

                ram_usage = atoi(q) * 1024;
            }

            fclose(fp);
        }

        printf("RAM usage: %d KB\n", ram_usage);
    }
}