//Code Llama-13B DATASET v1.0 Category: File handling ; Style: energetic
// Unique C File Handling Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    FILE *fp;
    char buffer[100];
    char *filename = "example.txt";
    char *mode = "w";
    char *text = "Hello, World!";

    // Open file in write mode
    fp = fopen(filename, mode);

    // Check if file opened successfully
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }

    // Write text to file
    fputs(text, fp);

    // Close file
    fclose(fp);

    // Open file in read mode
    fp = fopen(filename, "r");

    // Check if file opened successfully
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        exit(1);
    }

    // Read text from file
    fgets(buffer, 100, fp);

    // Print read text
    printf("Read text: %s\n", buffer);

    // Close file
    fclose(fp);

    return 0;
}