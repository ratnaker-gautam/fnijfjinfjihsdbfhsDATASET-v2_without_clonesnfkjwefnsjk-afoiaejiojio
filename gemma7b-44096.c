//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Define a CSV reader function
    void readCSV(char **data, int *numRows, char *filename)
    {
        FILE *file = fopen(filename, "r");
        if (file == NULL)
        {
            printf("Error opening file: %s", filename);
            exit(1);
        }

        // Allocate memory for the data and number of rows
        *numRows = 0;
        *data = NULL;

        // Read the file line by line
        char line[1024];
        while (fgets(line, 1024, file) != NULL)
        {
            // Count the number of rows
            (*numRows)++;

            // Allocate memory for each row
            *data = realloc(*data, (*numRows) * sizeof(char *));
            (*data)[*numRows - 1] = malloc(1024);

            // Store the line in the row
            strcpy((*data)[*numRows - 1], line);
        }

        fclose(file);
    }

    // Example usage
    char **data;
    int numRows;
    readCSV(&data, &numRows, "data.csv");

    // Print the data
    for (int i = 0; i < numRows; i++)
    {
        printf("%s\n", data[i]);
    }

    // Free the memory
    for (int i = 0; i < numRows; i++)
    {
        free(data[i]);
    }
    free(data);

    return 0;
}