//Falcon2-11B DATASET v1.0 Category: Data recovery tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main()
{
    FILE *fp;
    char line[256];
    int error_count = 0;

    if ((fp = fopen("data.txt", "r")) == NULL)
    {
        fprintf(stderr, "Error: Unable to open file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL)
    {
        int i;
        char *ptr;

        for (i = 0; i < sizeof(line); i++)
        {
            if (isdigit(line[i]))
            {
                ptr = strchr(line, ',');
                if (ptr!= NULL)
                {
                    *ptr = '\0';
                    error_count++;
                    printf("Error: Missing data at line %d\n", i + 1);
                }
                else
                {
                    printf("Error: Missing data at line %d\n", i + 1);
                }
            }
        }
    }

    fclose(fp);

    if (error_count > 0)
    {
        fprintf(stderr, "Error: %d errors found\n", error_count);
        exit(1);
    }

    return 0;
}