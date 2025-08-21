//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: intelligent
#include <stdio.h>

#define NUM_BITS 8

void set_bit(unsigned char* byte, int bit_index)
{
    *byte |= (1 << bit_index);
}

int get_bit(unsigned char* byte, int bit_index)
{
    return (*byte >> bit_index) & 1;
}

void clear_bit(unsigned char* byte, int bit_index)
{
    *byte &= ~(1 << bit_index);
}

void toggle_bit(unsigned char* byte, int bit_index)
{
    *byte ^= (1 << bit_index);
}

int main()
{
    unsigned char byte;

    // Set the 5th bit
    set_bit(&byte, 4);

    // Get the value of the 5th bit
    if (get_bit(&byte, 4))
    {
        printf("The 5th bit is set.\n");
    }
    else
    {
        printf("The 5th bit is not set.\n");
    }

    // Clear the 5th bit
    clear_bit(&byte, 4);

    // Toggle the 5th bit
    toggle_bit(&byte, 4);

    // Get the value of the 5th bit
    if (get_bit(&byte, 4))
    {
        printf("The 5th bit is set.\n");
    }
    else
    {
        printf("The 5th bit is not set.\n");
    }

    return 0;
}