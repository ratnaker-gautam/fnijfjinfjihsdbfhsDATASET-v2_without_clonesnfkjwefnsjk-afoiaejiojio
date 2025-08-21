//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Define a CSV file pointer
    FILE *csvFilePtr = NULL;

    // Open the CSV file
    csvFilePtr = fopen("data.csv", "r");

    // Check if the file is open
    if (csvFilePtr == NULL)
    {
        printf("Error opening CSV file.\n");
        exit(1);
    }

    // Allocate memory for the CSV data
    char **csvData = NULL;
    int csvRows = 0;
    int csvCols = 0;

    // Read the CSV file
    readCSVData(csvFilePtr, &csvData, &csvRows, &csvCols);

    // Print the CSV data
    for (int r = 0; r < csvRows; r++)
    {
        for (int c = 0; c < csvCols; c++)
        {
            printf("%s,", csvData[r][c]);
        }
        printf("\n");
    }

    // Free the CSV data
    free(csvData);

    // Close the CSV file
    fclose(csvFilePtr);

    return 0;
}

int readCSVData(FILE *filePtr, char ***data, int *rows, int *cols)
{
    // Read the number of rows and columns
    int numRows = 0;
    int numCols = 0;
    char line[1024];

    // Get the number of rows
    while (fgets(line, 1024, filePtr) != NULL)
    {
        numRows++;
    }

    // Get the number of columns
    rewind(filePtr);
    fgets(line, 1024, filePtr);
    char *columns = strtok(line, ",");
    numCols = countTokens(columns);

    // Allocate memory for the data
    *data = (char **)malloc(numRows * sizeof(char *));
    for (int r = 0; r < numRows; r++)
    {
        (*data)[r] = (char *)malloc(numCols * sizeof(char));
    }

    // Read the CSV data
    rewind(filePtr);
    fgets(line, 1024, filePtr);
    columns = strtok(line, ",");
    for (int r = 0; r < numRows; r++)
    {
        for (int c = 0; columns && c < numCols; c++)
        {
            *((*data)[r] + c) = strtok(columns, ",") ? strtok(columns, ",") : "";
        }
        fgets(line, 1024, filePtr);
        columns = strtok(line, ",");
    }

    // Return the number of rows and columns
    *rows = numRows;
    *cols = numCols;

    return 0;
}

int countTokens(char *str)
{
    int numTokens = 0;
    char *token = strtok(str, ",");

    while (token)
    {
        numTokens++;
        token = strtok(NULL, ",");
    }

    return numTokens;
}