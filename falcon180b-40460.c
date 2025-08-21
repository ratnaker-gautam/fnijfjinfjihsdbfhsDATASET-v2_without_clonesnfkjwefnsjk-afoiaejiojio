//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to create a new bitmap
void create_bitmap(unsigned char* bitmap, int size)
{
    memset(bitmap, 0, size);
}

// Function to set a bit in the bitmap
void set_bit(unsigned char* bitmap, int index)
{
    bitmap[index / 8] |= 1 << (index % 8);
}

// Function to clear a bit in the bitmap
void clear_bit(unsigned char* bitmap, int index)
{
    bitmap[index / 8] &= ~(1 << (index % 8));
}

// Function to check if a bit is set in the bitmap
int check_bit(unsigned char* bitmap, int index)
{
    return (bitmap[index / 8] & (1 << (index % 8)))!= 0;
}

// Function to count the number of set bits in the bitmap
int count_bits(unsigned char* bitmap, int size)
{
    int count = 0;
    for (int i = 0; i < size; i++)
    {
        if (bitmap[i / 8]!= 0)
        {
            count += (bitmap[i / 8] & (0xFF >> (i % 8))) == 0xFF;
        }
    }
    return count;
}

// Function to print the bitmap
void print_bitmap(unsigned char* bitmap, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d", check_bit(bitmap, i));
    }
    printf("\n");
}

int main()
{
    unsigned char bitmap[MAX_SIZE];
    create_bitmap(bitmap, MAX_SIZE);

    set_bit(bitmap, 5);
    set_bit(bitmap, 10);
    set_bit(bitmap, 15);

    print_bitmap(bitmap, MAX_SIZE);

    clear_bit(bitmap, 5);
    clear_bit(bitmap, 10);

    print_bitmap(bitmap, MAX_SIZE);

    int count = count_bits(bitmap, MAX_SIZE);
    printf("Number of set bits: %d\n", count);

    return 0;
}