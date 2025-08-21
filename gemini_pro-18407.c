//GEMINI-pro DATASET v1.0 Category: File handling ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Define the file name
    char fileName[] = "myFile.txt";

    // Open the file in write mode
    FILE *file = fopen(fileName, "w");

    // Check if the file was opened successfully
    if (file == NULL)
    {
        printf("Error opening the file %s", fileName);
        return 1;
    }

    // Define the data to write to the file
    char data[] = "Hello, world!\nThis is a test file.\n";

    // Write the data to the file
    fwrite(data, strlen(data), 1, file);

    // Close the file
    fclose(file);

    // Open the file in read mode
    file = fopen(fileName, "r");

    // Check if the file was opened successfully
    if (file == NULL)
    {
        printf("Error opening the file %s", fileName);
        return 1;
    }

    // Read the data from the file
    char buffer[100];
    while (fgets(buffer, sizeof(buffer), file))
    {
        printf("%s", buffer);
    }

    // Close the file
    fclose(file);

    return 0;
}