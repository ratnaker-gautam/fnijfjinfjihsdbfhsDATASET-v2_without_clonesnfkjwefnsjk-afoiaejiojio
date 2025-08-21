//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // A vibrant tapestry of code, woven with love...
    char **data = NULL;
    int rows = 0, cols = 0;
    FILE *fp = fopen("data.csv", "r");

    // Unravel the secrets of the CSV file...
    if (fp)
    {
        // Count the rows and columns like a master cartographer...
        char line[1024];
        while (fgets(line, 1024, fp) != NULL)
        {
            rows++;
            char *cell = strtok(line, ",");
            while (cell)
            {
                cols++;
                cell = strtok(NULL, ",");
            }
        }

        // Allocate memory like a cunning magician...
        data = malloc(rows * sizeof(char *) + rows);
        data[rows - 1] = NULL;
        for (int r = 0; r < rows; r++)
        {
            data[r] = malloc(cols * sizeof(char) + cols);
            data[r][cols - 1] = NULL;
        }

        // Fill the tapestry with data...
        rewind(fp);
        while (fgets(line, 1024, fp) != NULL)
        {
            char *cell = strtok(line, ",");
            int r = 0, c = 0;
            while (cell)
            {
                data[r][c] = strdup(cell);
                cell = strtok(NULL, ",");
                c++;
            }
            r++;
        }
    }

    // Admire the fruits of your labor...
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            printf("%s ", data[r][c]);
        }
        printf("\n");
    }

    // Free the memory like a wise warrior...
    for (int r = 0; r < rows; r++)
    {
        free(data[r]);
    }
    free(data);

    return 0;
}