//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

typedef struct HexadecimalConverter
{
    char input[MAX_BUFFER_SIZE];
    char output[MAX_BUFFER_SIZE];
    int input_length;
    int output_length;
} HexadecimalConverter;

HexadecimalConverter* convert_hexadecimal(char* input_string)
{
    HexadecimalConverter* converter = (HexadecimalConverter*)malloc(sizeof(HexadecimalConverter));

    converter->input_length = strlen(input_string);
    strcpy(converter->input, input_string);

    converter->output_length = 0;
    converter->output[0] = '\0';

    convert_hexadecimal_string(converter);

    return converter;
}

void convert_hexadecimal_string(HexadecimalConverter* converter)
{
    int i = 0;
    int j = 0;

    for (i = 0; i < converter->input_length; i++)
    {
        char nibble = converter->input[i] & 0xf0;
        char hex_digit = nibble >> 4;

        if (hex_digit != 0)
        {
            converter->output[j++] = hex_digit + 'a' - 1;
        }

        nibble = converter->input[i] & 0x0f;
        hex_digit = nibble >> 0;

        if (hex_digit != 0)
        {
            converter->output[j++] = hex_digit + 'a' - 1;
        }

        converter->output[j++] = ':';
    }

    converter->output[j - 1] = '\0';
}

int main()
{
    char* input_string = "1A B2 C3 D4 E5 F6";
    HexadecimalConverter* converter = convert_hexadecimal(input_string);

    printf("%s", converter->output);

    free(converter);

    return 0;
}