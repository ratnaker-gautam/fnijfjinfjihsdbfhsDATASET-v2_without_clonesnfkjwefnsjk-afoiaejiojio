//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char **data = NULL;
    int numRows = 0;
    char csvFile[] = "data.csv";

    // Open the CSV file
    FILE *fp = fopen(csvFile, "r");

    // If the file is open, read the number of rows
    if (fp)
    {
        char line[1024];
        while (fgets(line, 1024, fp) != NULL)
        {
            numRows++;
        }

        // Allocate memory for the data array
        data = (char **)malloc(numRows * sizeof(char *));

        // Read the data from the file again
        rewind(fp);
        while (fgets(line, 1024, fp) != NULL)
        {
            // Split the line into columns
            char *columns = strtok(line, ",");

            // Create a new row in the data array
            data[numRows - 1] = (char *)malloc(strlen(columns) + 1);

            // Copy the columns into the row
            strcpy(data[numRows - 1], columns);
        }

        // Close the file
        fclose(fp);
    }

    // Print the data
    for (int i = 0; i < numRows; i++)
    {
        for (int j = 0; data[i][j] != '\0'; j++)
        {
            printf("%s,", data[i][j]);
        }
        printf("\n");
    }

    // Free the memory
    for (int i = 0; i < numRows; i++)
    {
        free(data[i]);
    }
    free(data);

    return 0;
}