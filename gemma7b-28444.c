//Gemma-7B DATASET v1.0 Category: Arithmetic ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char num1[10] = "12";
    char num2[10] = "5";
    int i = 0;
    int carry = 0;
    int sum[10] = {0};

    // Loop over the digits of num1
    for (i = 0; num1[i] != '\0'; i++)
    {
        int num1_digit = num1[i] - '0';

        // Loop over the digits of num2
        for (int j = 0; num2[j] != '\0'; j++)
        {
            int num2_digit = num2[j] - '0';

            // Calculate the product of the two digits
            int product = num1_digit * num2_digit;

            // Add the product to the sum array
            sum[i + j] += product;

            // Check if the product is greater than the carry
            if (product > carry)
            {
                carry = product - carry;
            }
        }
    }

    // If there is a carry, add it to the sum
    if (carry)
    {
        sum[0] = carry;
    }

    // Print the sum
    for (i = 0; sum[i] != 0; i++)
    {
        printf("%d ", sum[i]);
    }

    printf("\n");

    return 0;
}