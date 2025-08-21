//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int offset = 0;
    int subnet_mask_length = 0;
    char subnet_mask[MAX_BUFFER_SIZE] = "";

    // Get the subnet mask from the user
    printf("Enter the subnet mask: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Strip the newline character from the buffer
    buffer[strcspn(buffer, "\n")] = '\0';

    // Calculate the subnet mask length
    subnet_mask_length = calculate_subnet_mask_length(buffer);

    // Build the subnet mask
    build_subnet_mask(subnet_mask_length, subnet_mask, buffer);

    // Print the subnet mask
    printf("Subnet mask: %s\n", subnet_mask);

    return 0;
}

int calculate_subnet_mask_length(char *subnet_mask)
{
    int length = 0;

    // Iterate over the subnet mask until a slash is found
    while (*subnet_mask && *subnet_mask != '/')
    {
        subnet_mask++;
        length++;
    }

    return length;
}

void build_subnet_mask(int length, char *subnet_mask, char *buffer)
{
    int i = 0;

    // Calculate the number of ones in the subnet mask
    int num_ones = length - 1;

    // Allocate memory for the subnet mask
    subnet_mask = malloc(num_ones + 1);

    // Set the subnet mask to all ones
    memset(subnet_mask, '1', num_ones);

    // Set the final bit to zero
    subnet_mask[num_ones] = 0;

    // Copy the subnet mask into the buffer
    memcpy(buffer, subnet_mask, num_ones + 1);
}