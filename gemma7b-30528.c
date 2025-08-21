//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void analyze_file(char *);

int main()
{
    char buffer[BUFFER_SIZE];
    FILE *fp;

    fp = fopen("log.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    fgets(buffer, BUFFER_SIZE, fp);
    analyze_file(buffer);

    fclose(fp);

    return 0;
}

void analyze_file(char *buffer)
{
    char *pattern = "MALWARE";
    int i, j, found = 0;

    for (i = 0; i < strlen(buffer); i++)
    {
        for (j = 0; j < strlen(pattern); j++)
        {
            if (buffer[i] == pattern[j])
            {
                found = 1;
            }
        }

        if (found)
        {
            printf("MALWARE FOUND!\n");
            break;
        }
    }

    if (!found)
    {
        printf("No malware found.\n");
    }
}