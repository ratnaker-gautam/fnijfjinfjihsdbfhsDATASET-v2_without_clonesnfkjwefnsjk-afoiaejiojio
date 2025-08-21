//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONVERT_LENGTH 20

typedef struct HexadecimalConverter
{
    char input[MAX_CONVERT_LENGTH];
    char output[MAX_CONVERT_LENGTH];
    int input_length;
    int output_length;
} HexadecimalConverter;

void convertHexadecimal(HexadecimalConverter *converter)
{
    int i, j, k, num, offset, valid = 0;
    char temp[MAX_CONVERT_LENGTH];

    converter->output_length = 0;

    // Validate input
    for (i = 0; i < converter->input_length; i++)
    {
        if ((converter->input[i] >= 'a' && converter->input[i] <= 'f') || (converter->input[i] >= 'A' && converter->input[i] <= 'F'))
        {
            valid = 1;
        }
        else
        {
            valid = 0;
            break;
        }
    }

    // Convert input to uppercase
    for (i = 0; i < converter->input_length; i++)
    {
        converter->input[i] = (converter->input[i] >= 'a' && converter->input[i] <= 'f') ? converter->input[i] - 32 : converter->input[i];
    }

    // Calculate offset and number of digits
    offset = converter->input_length % 2;
    num = converter->input_length / 2;

    // Convert to hexadecimal
    for (i = 0; i < num; i++)
    {
        int val = 0;
        for (j = 0; j < 2; j++)
        {
            k = converter->input[i * 2 + j] - '0';
            val += k * pow(16, j);
        }
        sprintf(temp, "%x", val);
        strcat(converter->output, temp);
        converter->output_length++;
    }

    // Add offset if necessary
    if (offset)
    {
        sprintf(temp, "%x", offset);
        strcat(converter->output, temp);
        converter->output_length++;
    }

    // Null terminate output
    converter->output[converter->output_length] = '\0';
}

int main()
{
    HexadecimalConverter converter;
    converter.input_length = 10;
    strcpy(converter.input, "A1B2C3");
    convertHexadecimal(&converter);
    printf("Output: %s\n", converter.output);

    return 0;
}