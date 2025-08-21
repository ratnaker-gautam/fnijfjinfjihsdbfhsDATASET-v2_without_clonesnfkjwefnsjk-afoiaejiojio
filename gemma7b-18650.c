//Gemma-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char input_buffer[MAX_BUFFER_SIZE];
    char output_buffer[MAX_BUFFER_SIZE];
    int input_length;
    int i;

    printf("Enter hexadecimal number: ");
    scanf("%s", input_buffer);

    input_length = strlen(input_buffer);

    for (i = 0; i < input_length; i++)
    {
        if (!((input_buffer[i] >= 'a' && input_buffer[i] <= 'f') || (input_buffer[i] >= 'A' && input_buffer[i] <= 'F') || (input_buffer[i] >= '0' && input_buffer[i] <= '9')))
        {
            printf("Error: Invalid input.\n");
            return 1;
        }
    }

    convert_hex_to_decimal(input_buffer, output_buffer);

    printf("Decimal equivalent: %s\n", output_buffer);

    return 0;
}

void convert_hex_to_decimal(char *input, char *output)
{
    int i;
    int decimal_value = 0;
    int exponent = 0;

    for (i = strlen(input) - 1; i >= 0; i--)
    {
        int digit_value = input[i] - 'a' + 10;
        if (digit_value < 0)
            digit_value = input[i] - 'A' + 10;
        decimal_value += digit_value * pow(16, exponent);
        exponent++;
    }

    sprintf(output, "%d", decimal_value);
}