//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA_LENGTH 1024 // maximum length of data to be checksummed

// calculates the checksum of the given data
unsigned short calculate_checksum(unsigned char* data, int data_length)
{
    unsigned short checksum = 0;
    for (int i = 0; i < data_length; i++)
    {
        checksum += data[i];
    }
    return checksum;
}

// converts a hexadecimal string to an integer
unsigned int hex_to_int(char* hex)
{
    unsigned int result = 0;
    for (int i = 0; i < strlen(hex); i++)
    {
        if (hex[i] >= '0' && hex[i] <= '9')
        {
            result = result * 16 + (hex[i] - '0');
        }
        else if (hex[i] >= 'A' && hex[i] <= 'F')
        {
            result = result * 16 + (hex[i] - 'A' + 10);
        }
        else if (hex[i] >= 'a' && hex[i] <= 'f')
        {
            result = result * 16 + (hex[i] - 'a' + 10);
        }
        else
        {
            printf("Invalid character in hex string: %c\n", hex[i]);
            exit(1);
        }
    }
    return result;
}

// prints a hexadecimal string
void print_hex(unsigned char* data, int data_length)
{
    for (int i = 0; i < data_length; i++)
    {
        printf("%02X ", data[i]);
    }
    printf("\n");
}

// prints the checksum of the given data
void print_checksum(unsigned char* data, int data_length, unsigned short checksum)
{
    printf("Checksum: %04X\n", checksum);
}

int main()
{
    unsigned char data[MAX_DATA_LENGTH];
    int data_length = 0;

    // read data from standard input
    while (fread(data + data_length, 1, 1, stdin) == 1)
    {
        data_length++;
    }

    // calculate checksum
    unsigned short checksum = calculate_checksum(data, data_length);

    // print checksum
    print_checksum(data, data_length, checksum);

    return 0;
}