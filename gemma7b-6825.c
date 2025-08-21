//Gemma-7B DATASET v1.0 Category: Data mining ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

int main()
{
    // Define an array of strings
    char **arr = NULL;
    int size = 0;

    // Allocate memory for the array
    arr = malloc(MAX_SIZE * sizeof(char *));

    // Get the number of lines in a text file
    int lines = countLines("mytext.txt");

    // Print the number of lines
    printf("Number of lines in mytext.txt: %d\n", lines);

    // Read the text file line by line
    readLines("mytext.txt", arr, &size);

    // Print the lines
    for (int i = 0; i < size; i++)
    {
        printf("%s\n", arr[i]);
    }

    // Free the memory allocated for the array
    free(arr);

    return 0;
}

int countLines(char *file)
{
    FILE *fp = fopen(file, "r");
    int lines = 0;

    if (fp)
    {
        while (!feof(fp))
        {
            getc(fp);
            lines++;
        }

        fclose(fp);
    }

    return lines;
}

void readLines(char *file, char **arr, int *size)
{
    FILE *fp = fopen(file, "r");
    int i = 0;

    if (fp)
    {
        while (!feof(fp))
        {
            arr[i] = malloc(MAX_SIZE * sizeof(char));
            fgets(arr[i], MAX_SIZE, fp);
            i++;
        }

        *size = i;

        fclose(fp);
    }
}