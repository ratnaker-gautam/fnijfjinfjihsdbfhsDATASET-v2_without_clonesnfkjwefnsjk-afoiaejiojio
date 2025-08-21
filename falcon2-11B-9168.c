//Falcon2-11B DATASET v1.0 Category: Checksum Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate checksum
int calculate_checksum(char* str)
{
    // Initialize the checksum to 0
    int checksum = 0;
    
    // Iterate over each character in the string
    for (int i = 0; i < strlen(str); i++)
    {
        // Add the ASCII value of the character to the checksum
        checksum += (int) str[i];
    }
    
    // Divide the checksum by 2
    checksum /= 2;
    
    // If the checksum is odd, add 1 to it
    if (checksum % 2 == 1)
    {
        checksum++;
    }
    
    return checksum;
}

// Function to print the checksum
void print_checksum(char* str, int checksum)
{
    // Print the original string
    printf("%s\n", str);
    
    // Print the checksum
    printf("Checksum: %d\n", checksum);
}

// Main function
int main()
{
    // Get input string from user
    printf("Enter a string: ");
    char str[100];
    fgets(str, sizeof(str), stdin);
    
    // Calculate checksum
    int checksum = calculate_checksum(str);
    
    // Print checksum
    print_checksum(str, checksum);
    
    return 0;
}