//Falcon-180B DATASET v1.0 Category: Error handling ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100

int main(int argc, char *argv[])
{
    if (argc!= 3)
    {
        printf("Error: Invalid number of arguments.\n");
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL)
    {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL)
    {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL)
    {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL)
        {
            int len = strlen(token);
            if (len > 0 && token[0] == '#')
            {
                // Skip comment lines
                token = strtok(NULL, " \t\n\r\f\v");
                continue;
            }

            fprintf(output_file, "%s ", token);
            token = strtok(NULL, " \t\n\r\f\v");
        }
        fprintf(output_file, "\n");
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}