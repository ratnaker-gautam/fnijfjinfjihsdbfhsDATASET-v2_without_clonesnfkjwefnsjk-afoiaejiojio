//Falcon2-11B DATASET v1.0 Category: Hexadecimal Converter ; Style: surrealist
#include <stdio.h>
#include <string.h>

int main()
{
    char hex_code[100];
    char bin_code[100];

    printf("Enter a hexadecimal number: ");
    scanf("%s", hex_code);

    printf("Hexadecimal to binary conversion:\n");
    hex_to_bin(hex_code, bin_code);
    printf("%s\n", bin_code);

    printf("Binary to hexadecimal conversion:\n");
    bin_to_hex(bin_code, hex_code);
    printf("%s\n", hex_code);

    return 0;
}

// Function to convert hexadecimal to binary
void hex_to_bin(char* hex_code, char* bin_code)
{
    int i;
    for (i = 0; i < strlen(hex_code); i++)
    {
        if (isalpha(hex_code[i]))
        {
            bin_code[i] = '0';
        }
        else
        {
            bin_code[i] = '1';
        }
    }
}

// Function to convert binary to hexadecimal
void bin_to_hex(char* bin_code, char* hex_code)
{
    int i;
    for (i = 0; i < strlen(bin_code); i++)
    {
        if (bin_code[i] == '0')
        {
            hex_code[i] = '0';
        }
        else if (bin_code[i] == '1')
        {
            hex_code[i] = '1';
        }
        else if (bin_code[i] == '2')
        {
            hex_code[i] = '2';
        }
        else if (bin_code[i] == '3')
        {
            hex_code[i] = '3';
        }
        else if (bin_code[i] == '4')
        {
            hex_code[i] = '4';
        }
        else if (bin_code[i] == '5')
        {
            hex_code[i] = '5';
        }
        else if (bin_code[i] == '6')
        {
            hex_code[i] = '6';
        }
        else if (bin_code[i] == '7')
        {
            hex_code[i] = '7';
        }
        else if (bin_code[i] == '8')
        {
            hex_code[i] = '8';
        }
        else if (bin_code[i] == '9')
        {
            hex_code[i] = '9';
        }
        else if (bin_code[i] == 'A')
        {
            hex_code[i] = '10';
        }
        else if (bin_code[i] == 'B')
        {
            hex_code[i] = '11';
        }
        else if (bin_code[i] == 'C')
        {
            hex_code[i] = '12';
        }
        else if (bin_code[i] == 'D')
        {
            hex_code[i] = '13';
        }
        else if (bin_code[i] == 'E')
        {
            hex_code[i] = '14';
        }
        else if (bin_code[i] == 'F')
        {
            hex_code[i] = '15';
        }
    }
}