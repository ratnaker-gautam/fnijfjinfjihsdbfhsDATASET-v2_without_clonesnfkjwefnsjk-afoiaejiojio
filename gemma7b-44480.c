//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char **csv_reader(char **data, int **row_num, char **header)
    {
        int row_cnt = 0;
        char *line = NULL;
        FILE *fp = fopen("data.csv", "r");

        // Allocate memory for header and data
        header = malloc(100);
        data = malloc(1000);

        // Read the header line
        getline(fp, header, 100);

        // Count the number of rows
        while (getline(fp, line, 1000) != NULL)
        {
            row_cnt++;
        }

        // Allocate memory for data rows
        data = realloc(data, row_cnt * 1000);

        // Read the data rows
        for (int i = 0; i < row_cnt; i++)
        {
            getline(fp, data[i], 1000);
        }

        *row_num = row_cnt;
        fclose(fp);

        return data;
    }

    char **data = csv_reader(NULL, NULL, NULL);

    // Print the data
    for (int i = 0; data[i] != NULL; i++)
    {
        printf("%s\n", data[i]);
    }

    return 0;
}