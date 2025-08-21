//Gemma-7B DATASET v1.0 Category: Data recovery tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

void data_recovery(char *filename)
{
    FILE *fp;
    char *buffer;
    int size, i, j;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    rewind(fp);

    buffer = malloc(size);
    if (buffer == NULL)
    {
        printf("Error allocating memory.\n");
        fclose(fp);
        return;
    }

    fread(buffer, size, 1, fp);
    fclose(fp);

    for (i = 0; i < size; i++)
    {
        for (j = 0; j < 8; j++)
        {
            if ((buffer[i] & (1 << j)) != 0)
            {
                printf("%c ", buffer[i] & (1 << j));
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }

    free(buffer);
}

int main()
{
    data_recovery("data.txt");
    return 0;
}