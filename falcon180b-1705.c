//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: optimized
#include<stdio.h>

//function to count the number of set bits in an integer
int count_bits(unsigned int n)
{
    int count = 0;
    while(n)
    {
        if(n & 1)
        {
            count++;
        }
        n >>= 1;
    }
    return count;
}

//function to reverse the bits of an integer
unsigned int reverse_bits(unsigned int n)
{
    unsigned int reversed = 0;
    int i = 0;
    while(n)
    {
        reversed |= n & 1 << i;
        n >>= 1;
        i++;
    }
    return reversed;
}

//function to check if a number is a power of two
int is_power_of_two(unsigned int n)
{
    if(n == 0)
    {
        return 0;
    }
    while(n % 2 == 0)
    {
        n /= 2;
    }
    return n == 1;
}

//function to set a specific bit in an integer
unsigned int set_bit(unsigned int n, int pos)
{
    return n | (1 << pos);
}

//function to clear a specific bit in an integer
unsigned int clear_bit(unsigned int n, int pos)
{
    return n & ~(1 << pos);
}

//function to toggle a specific bit in an integer
unsigned int toggle_bit(unsigned int n, int pos)
{
    return n ^ (1 << pos);
}

int main()
{
    int num_bits = count_bits(0b101010);
    printf("Number of set bits: %d\n", num_bits);

    unsigned int num = 0b101010;
    unsigned int reversed = reverse_bits(num);
    printf("Reversed bits: %u\n", reversed);

    int is_power = is_power_of_two(8);
    printf("Is power of two: %d\n", is_power);

    unsigned int set_bit_num = set_bit(0b101010, 3);
    printf("Set bit at position 3: %u\n", set_bit_num);

    unsigned int clear_bit_num = clear_bit(0b101010, 3);
    printf("Cleared bit at position 3: %u\n", clear_bit_num);

    unsigned int toggle_bit_num = toggle_bit(0b101010, 3);
    printf("Toggled bit at position 3: %u\n", toggle_bit_num);

    return 0;
}