//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 80

// Function prototypes
void read_file(FILE *fp, char *buffer);
void reverse_string(char *str);
void reverse_lines(FILE *fp);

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

    char buffer[MAX_LINE_SIZE];
    while (fgets(buffer, MAX_LINE_SIZE, input_file)!= NULL)
    {
        reverse_string(buffer);
        fprintf(output_file, "%s", buffer);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}

void read_file(FILE *fp, char *buffer)
{
    int c;
    while ((c = fgetc(fp))!= EOF)
    {
        *(buffer++) = c;
    }
    *buffer = '\0';
}

void reverse_string(char *str)
{
    int length = strlen(str);
    int i, j;
    for (i = 0, j = length - 1; i < j; i++, j--)
    {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void reverse_lines(FILE *fp)
{
    char buffer[MAX_LINE_SIZE];
    while (fgets(buffer, MAX_LINE_SIZE, fp)!= NULL)
    {
        reverse_string(buffer);
        fprintf(fp, "%s", buffer);
    }
}