//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct HexadecimalConverter
{
    char buffer[MAX_BUFFER_SIZE];
    int index;
    int converted_value;
} HexadecimalConverter;

HexadecimalConverter* createHexadecimalConverter()
{
    HexadecimalConverter* converter = malloc(sizeof(HexadecimalConverter));
    converter->index = 0;
    converter->converted_value = 0;
    return converter;
}

void addHexCharacter(HexadecimalConverter* converter, char character)
{
    if (converter->index >= MAX_BUFFER_SIZE - 1)
    {
        return;
    }

    converter->buffer[converter->index++] = character;
}

int convertHexToInteger(HexadecimalConverter* converter)
{
    int value = 0;
    int i = converter->index - 1;

    for (; i >= 0; i--)
    {
        char character = converter->buffer[i];

        if (character >= 'a' && character <= 'f')
        {
            value += (character - 'a' + 10) * pow(16, converter->index - i - 1);
        }
        else if (character >= 'A' && character <= 'F')
        {
            value += (character - 'A' + 10) * pow(16, converter->index - i - 1);
        }
        else
        {
            return -1;
        }
    }

    return value;
}

int main()
{
    HexadecimalConverter* converter = createHexadecimalConverter();

    addHexCharacter(converter, '5');
    addHexCharacter(converter, 'a');
    addHexCharacter(converter, 'f');

    int converted_value = convertHexToInteger(converter);

    printf("Converted value: %d\n", converted_value);

    return 0;
}