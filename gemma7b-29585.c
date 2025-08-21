//Gemma-7B DATASET v1.0 Category: File handling ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "dragon_scroll.txt"

void read_scroll(FILE *fp)
{
    char line[256];
    int i = 0;

    while (fgets(line, 256, fp) != NULL)
    {
        printf("%s", line);
        i++;
    }

    printf("\nTotal lines read: %d", i);
}

void write_scroll(FILE *fp, char *message)
{
    fprintf(fp, "%s\n", message);
}

int main()
{
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL)
    {
        printf("Error opening file.");
        return EXIT_FAILURE;
    }

    read_scroll(fp);

    fclose(fp);

    fp = fopen(FILE_NAME, "a");
    if (fp == NULL)
    {
        printf("Error opening file.");
        return EXIT_FAILURE;
    }

    write_scroll(fp, "The dragon roared, and the hero fell.");

    fclose(fp);

    return EXIT_SUCCESS;
}