//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char inputBuffer[MAX_BUFFER_SIZE];
    int inputLength = 0;
    char outputBuffer[MAX_BUFFER_SIZE];
    int outputLength = 0;

    // Enter the hexadecimal number:
    printf("Enter a hexadecimal number: ");
    scanf("%s", inputBuffer);

    // Calculate the length of the input:
    inputLength = strlen(inputBuffer);

    // Convert the input to uppercase:
    for (int i = 0; i < inputLength; i++)
    {
        inputBuffer[i] = toupper(inputBuffer[i]);
    }

    // Check if the input is valid:
    if (!isValidHex(inputBuffer, inputLength))
    {
        printf("Error: Invalid input.\n");
        return 1;
    }

    // Convert the input to hexadecimal:
    convertHex(inputBuffer, outputBuffer, &outputLength);

    // Print the output:
    printf("The hexadecimal number is: ");
    printf("%s\n", outputBuffer);

    return 0;
}

int isValidHex(char *buffer, int length)
{
    for (int i = 0; i < length; i++)
    {
        if (!((buffer[i] >= 'A' && buffer[i] <= 'F') || (buffer[i] >= 'a' && buffer[i] <= 'f') || (buffer[i] >= '0' && buffer[i] <= '9')))
        {
            return 0;
        }
    }

    return 1;
}

void convertHex(char *input, char *output, int *length)
{
    int inputLength = strlen(input);
    int outputIndex = 0;

    for (int i = 0; i < inputLength; i++)
    {
        int digit = input[i] - 'A' + 10;
        char hexDigit = digit % 16 + 'A';
        output[outputIndex++] = hexDigit;
    }

    *length = outputIndex;
}