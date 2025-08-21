//Gemma-7B DATASET v1.0 Category: Temperature monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define TEMP_FILE "/tmp/temp.txt"

int main()
{
    FILE *fp;
    char buff[1024];
    int i, t = 0, f = 0;
    struct stat sb;
    char *p, *q;

    fp = fopen(TEMP_FILE, "r");
    if (fp == NULL)
    {
        printf("Error opening temp file!");
        exit(1);
    }

    while (1)
    {
        sleep(1);

        stat(TEMP_FILE, &sb);
        if (sb.st_size != t)
        {
            t = sb.st_size;
            rewind(fp);
            memset(buff, 0, 1024);
            fread(buff, t, 1, fp);

            p = strstr(buff, "Temp:");
            if (p)
            {
                q = strchr(p, 'C');
                if (q)
                {
                    i = atoi(q) - 20;
                    printf("Current temperature: %d degrees Celsius\n", i);

                    if (i > f)
                    {
                        f = i;
                        printf("WARNING: Temperature exceeded previous high of %d degrees Celsius!\n", f);
                    }
                }
            }
        }
    }
}