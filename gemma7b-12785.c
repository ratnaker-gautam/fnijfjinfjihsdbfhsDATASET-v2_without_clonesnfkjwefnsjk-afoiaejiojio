//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char **res = NULL;
    char **temp = NULL;
    char buff[1024];
    int i = 0, j = 0, k = 0, l = 0, n = 0, pos = 0;

    printf("Enter the resume text: ");
    fgets(buff, 1024, stdin);

    res = malloc(n);
    temp = malloc(n);

    // Parsing the resume text
    while (buff[i] != '\0')
    {
        // Identifying the header section
        if (buff[i] == 'H' && buff[i+1] == 'ead')
        {
            // Allocating memory for the header section
            res = realloc(res, (k + 1) * sizeof(char *));
            res[k++] = malloc(l);

            // Storing the header section
            temp = malloc(l);
            memcpy(temp, buff + i, l);
            res[k - 1] = temp;
        }

        // Identifying the skills section
        else if (buff[i] == 'S' && buff[i+1] == 'kills')
        {
            // Allocating memory for the skills section
            res = realloc(res, (k + 1) * sizeof(char *));
            res[k++] = malloc(l);

            // Storing the skills section
            temp = malloc(l);
            memcpy(temp, buff + i, l);
            res[k - 1] = temp;
        }

        // Incrementing the position of the cursor
        i++;
    }

    // Printing the results
    for (i = 0; i < k; i++)
    {
        printf("Section: %s\n", res[i]);
    }

    // Freeing the memory
    for (i = 0; i < k; i++)
    {
        free(res[i]);
    }
    free(res);
    free(temp);

    return 0;
}