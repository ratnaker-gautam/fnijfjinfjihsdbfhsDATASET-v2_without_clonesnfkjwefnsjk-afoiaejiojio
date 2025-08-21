//Falcon2-11B DATASET v1.0 Category: Arithmetic ; Style: Cryptic
#include <stdio.h>

int main()
{
    // Cryptic 1:
    // Using the secret code '1' to calculate the sum of 'a' and 'b'.
    int a = 1;
    int b = 2;
    int sum = a + b;

    // Cryptic 2:
    // Using the secret code '2' to check if 'a' is greater than 'b'.
    if (a > b)
    {
        printf("a is greater than b.\n");
    }
    else
    {
        printf("b is greater than a.\n");
    }

    // Cryptic 3:
    // Using the secret code '3' to print the square of 'a'.
    int a_square = a * a;
    printf("The square of 'a' is %d.\n", a_square);

    // Cryptic 4:
    // Using the secret code '4' to print the product of 'a' and 'b'.
    printf("The product of 'a' and 'b' is %d.\n", a * b);

    // Cryptic 5:
    // Using the secret code '5' to calculate the remainder of 'a' divided by 'b'.
    int remainder = a % b;
    printf("The remainder of 'a' divided by 'b' is %d.\n", remainder);

    // Cryptic 6:
    // Using the secret code '6' to check if 'a' is divisible by 'b'.
    if (a % b == 0)
    {
        printf("a is divisible by b.\n");
    }
    else
    {
        printf("a is not divisible by b.\n");
    }

    // Cryptic 7:
    // Using the secret code '7' to print the maximum of 'a' and 'b'.
    int max_num = a > b? a : b;
    printf("The maximum of 'a' and 'b' is %d.\n", max_num);

    // Cryptic 8:
    // Using the secret code '8' to calculate the power of 'a' raised to 'b'.
    int power = a < b? 1 : 0;
    for (int i = 1; i <= b; i++)
    {
        power *= a;
    }
    printf("The power of 'a' raised to 'b' is %d.\n", power);

    // Cryptic 9:
    // Using the secret code '9' to print the average of 'a' and 'b'.
    int average = (a + b) / 2;
    printf("The average of 'a' and 'b' is %d.\n", average);

    // Cryptic 10:
    // Using the secret code '10' to check if 'a' is odd.
    if (a % 2!= 0)
    {
        printf("'a' is odd.\n");
    }
    else
    {
        printf("'a' is even.\n");
    }

    return 0;
}