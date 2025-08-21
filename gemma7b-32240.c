//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

char **readCSV(char *filename)
{
    char **data = NULL;
    FILE *fp = NULL;
    char buffer[MAX_BUFFER_SIZE];
    int numRows = 0;
    int i, j, k;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return NULL;
    }

    // Count the number of rows in the CSV file
    while (fgets(buffer, MAX_BUFFER_SIZE, fp) != NULL)
    {
        numRows++;
    }

    // Allocate memory for the data array
    data = malloc(numRows * sizeof(char *));
    if (data == NULL)
    {
        fclose(fp);
        return NULL;
    }

    // Read the CSV file again and store the data in the array
    rewind(fp);
    for (i = 0; i < numRows; i++)
    {
        data[i] = malloc(MAX_BUFFER_SIZE);
        fgets(data[i], MAX_BUFFER_SIZE, fp);
    }

    fclose(fp);

    return data;
}

int main()
{
    char **data = readCSV("data.csv");
    if (data == NULL)
    {
        return 1;
    }

    // Print the data
    for (int i = 0; i < 10; i++)
    {
        printf("%s\n", data[i]);
    }

    // Free the memory
    for (int i = 0; i < 10; i++)
    {
        free(data[i]);
    }
    free(data);

    return 0;
}