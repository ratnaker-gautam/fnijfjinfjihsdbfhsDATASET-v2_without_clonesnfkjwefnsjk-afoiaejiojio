//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLUMNS 1000

int main(int argc, char* argv[])
{
    // Check if the correct number of arguments are provided
    if (argc!= 2)
    {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the CSV file
    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        fprintf(stderr, "Could not open file '%s'\n", argv[1]);
        return 1;
    }

    // Read the file line by line
    char line[MAX_COLUMNS + 1];
    char* token;
    char* column;
    int row = 0;
    while (fgets(line, sizeof(line), fp))
    {
        // Split the line into columns
        token = strtok(line, ",");
        while (token!= NULL)
        {
            // Check if the column is a valid number
            column = strtok(NULL, ",");
            if (column == NULL)
            {
                fprintf(stderr, "Invalid column at row %d\n", row);
                continue;
            }
            else if (isdigit(column[0]))
            {
                // Convert the column to an integer
                int value = atoi(column);
                printf("%d\n", value);
            }
            else
            {
                fprintf(stderr, "Invalid column at row %d\n", row);
                continue;
            }

            // Get the next column
            token = strtok(NULL, ",");
        }

        // Increment the row counter
        row++;
    }

    // Close the file
    fclose(fp);

    return 0;
}