//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void log_analyzer(char *log_file)
{
    FILE *fp = fopen(log_file, "r");
    char line[1024];
    char *p, *q, *r;
    int lines = 0;
    int errors = 0;
    int warnings = 0;

    if (fp == NULL)
    {
        perror("Error opening log file");
        return;
    }

    while (fgets(line, 1024, fp) != NULL)
    {
        lines++;
        p = strstr(line, "ERROR");
        if (p)
        {
            errors++;
        }
        q = strstr(line, "WARNING");
        if (q)
        {
            warnings++;
        }
    }

    fclose(fp);

    printf("Log file analysis:\n");
    printf("--------------------\n");
    printf("Number of lines: %d\n", lines);
    printf("Number of errors: %d\n", errors);
    printf("Number of warnings: %d\n", warnings);
    printf("--------------------\n");
}

int main()
{
    log_analyzer("my_log.txt");

    return 0;
}