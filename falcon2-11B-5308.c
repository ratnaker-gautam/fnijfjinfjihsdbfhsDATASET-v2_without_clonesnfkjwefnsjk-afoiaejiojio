//Falcon2-11B DATASET v1.0 Category: Binary Converter ; Style: careful
#include <stdio.h>
#include <string.h>

// function to convert binary to decimal
int binaryToDecimal(char binary[])
{
    int decimal = 0;
    int power = 0;
    int i = 0;

    // iterate over the binary string
    for (i = 0; i < strlen(binary); i++)
    {
        // get the binary digit
        char digit = binary[i];

        // calculate the decimal value of the digit
        decimal += digit - '0';

        // calculate the power
        power += 1;

        // calculate the new power value
        power = power * 2;
    }

    // return the decimal value
    return decimal;
}

// function to convert decimal to binary
char decimalToBinary(int decimal)
{
    int binary[100] = {0};
    int i = 0;
    int power = 0;

    // loop over the decimal value
    while (decimal > 0)
    {
        // calculate the remainder
        int remainder = decimal % 2;

        // store the remainder in the binary array
        binary[i] = remainder + '0';

        // update the decimal value
        decimal = decimal / 2;

        // increment the power value
        power += 1;

        // increment the array index
        i++;
    }

    // reverse the binary array
    for (int j = i - 1; j >= 0; j--)
    {
        char temp = binary[j];
        binary[j] = binary[i - 1];
        binary[i - 1] = temp;
    }

    // return the binary string
    return (char *)binary;
}

int main()
{
    char binary[100] = "110011001101";
    int decimal = binaryToDecimal(binary);
    char binary2 = decimalToBinary(decimal);

    printf("Binary: %s\n", binary);
    printf("Decimal: %d\n", decimal);
    printf("Binary: %s\n", binary2);

    return 0;
}