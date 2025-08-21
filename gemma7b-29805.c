//Gemma-7B DATASET v1.0 Category: Data mining ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void main()
{
    char **data = NULL;
    int i, j, k, l, num_records = 0, num_attributes = 0;

    // Allocate memory for the data
    data = (char **)malloc(MAX * sizeof(char *));
    for (i = 0; i < MAX; i++)
    {
        data[i] = (char *)malloc(MAX * sizeof(char));
    }

    // Read the data
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL)
    {
        printf("Error reading file\n");
        exit(1);
    }

    // Count the number of records and attributes
    while (!feof(fp))
    {
        char line[MAX];
        fgets(line, MAX, fp);
        num_records++;
        for (j = 0; line[j] != '\0'; j++)
        {
            if (line[j] != ',')
            {
                num_attributes++;
            }
        }
    }

    // Fill the data array
    fp = fopen("data.txt", "r");
    if (fp == NULL)
    {
        printf("Error reading file\n");
        exit(1);
    }

    while (!feof(fp))
    {
        char line[MAX];
        fgets(line, MAX, fp);
        k = 0;
        for (i = 0; line[i] != '\0'; i++)
        {
            if (line[i] != ',')
            {
                data[num_records - 1][k++] = line[i];
            }
        }
        data[num_records - 1][k] = '\0';
        num_records++;
    }

    // Print the data
    for (i = 0; i < num_records; i++)
    {
        for (j = 0; j < num_attributes; j++)
        {
            printf("%s,", data[i][j]);
        }
        printf("\n");
    }

    // Free the memory
    for (i = 0; i < MAX; i++)
    {
        free(data[i]);
    }
    free(data);

    return 0;
}