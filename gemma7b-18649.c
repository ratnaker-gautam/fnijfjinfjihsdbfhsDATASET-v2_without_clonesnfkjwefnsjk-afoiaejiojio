//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

typedef struct HexadecimalConverter
{
    char *buffer;
    int position;
    int capacity;
} HexadecimalConverter;

HexadecimalConverter *createHexadecimalConverter(int capacity)
{
    HexadecimalConverter *converter = (HexadecimalConverter *)malloc(sizeof(HexadecimalConverter));
    converter->buffer = (char *)malloc(capacity * MAX_BUFFER_SIZE);
    converter->position = 0;
    converter->capacity = capacity;
    return converter;
}

void addHexValue(HexadecimalConverter *converter, int value)
{
    char hexValue[3];
    sprintf(hexValue, "%02x", value);
    addHexCharacter(converter, hexValue);
}

void addHexCharacter(HexadecimalConverter *converter, char character)
{
    if (converter->position >= converter->capacity)
    {
        return;
    }

    converter->buffer[converter->position++] = character;
}

void printHex(HexadecimalConverter *converter)
{
    for (int i = 0; i < converter->position; i++)
    {
        printf("%c ", converter->buffer[i]);
    }

    printf("\n");
}

int main()
{
    HexadecimalConverter *converter = createHexadecimalConverter(10);
    addHexValue(converter, 0x12);
    addHexValue(converter, 0x34);
    addHexValue(converter, 0x56);
    printHex(converter);

    return 0;
}