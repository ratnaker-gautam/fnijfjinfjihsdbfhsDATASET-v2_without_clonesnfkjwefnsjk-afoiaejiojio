//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAX 1024

int main()
{
    char str[MAX];
    int i, count = 0, size = 0, originalSize = 0;
    FILE *fp;

    printf("Enter the file name: ");
    scanf("%s", str);

    fp = fopen(str, "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    // Calculate the original size of the file
    originalSize = calculateFileSize(fp);

    // Allocate memory for the compressed data
    char *compressedData = malloc(originalSize);

    // Compress the data
    compress(fp, compressedData);

    // Calculate the size of the compressed data
    size = calculateFileSize(compressedData);

    // Print the size of the compressed data
    printf("The size of the compressed data is: %d bytes\n", size);

    // Free the memory
    free(compressedData);

    fclose(fp);

    return 0;
}

int calculateFileSize(FILE *fp)
{
    int size = 0;

    while (!feof(fp))
    {
        size++;
        getc(fp);
    }

    return size;
}

void compress(FILE *fp, char *compressedData)
{
    int i, count = 0, ch;

    while ((ch = getc(fp)) != EOF)
    {
        count++;

        if (count % 4 == 0)
        {
            compressedData[i++] = (ch << 2) | count;
            count = 0;
        }
        else
        {
            compressedData[i++] = ch;
        }
    }

    compressedData[i] = '\0';
}