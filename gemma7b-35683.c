//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int index = 0;
    int line_number = 1;
    FILE *fp = fopen("poem.txt", "r");

    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(buffer, MAX_BUFFER_SIZE, fp) != NULL)
    {
        // Strip newline character
        char *line = strchr(buffer, '\n');
        if (line)
        {
            *line = '\0';
        }

        // Indent lines starting with a vowel
        if (buffer[0] >= 'a' && buffer[0] <= 'z')
        {
            int num_spaces = 2;
            for (int i = 0; buffer[i] != '\0'; i++)
            {
                if (buffer[i] == ' ')
                {
                    num_spaces++;
                }
            }

            for (int i = 0; i < num_spaces; i++)
            {
                printf(" ");
            }
        }

        // Print the line
        printf("%s\n", buffer);

        line_number++;
    }

    fclose(fp);

    return 0;
}