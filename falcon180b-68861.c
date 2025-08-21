//Falcon-180B DATASET v1.0 Category: Recursive ; Style: secure
#include <stdio.h>
#include <stdlib.h>

// Function to reverse a string
void reverseString(char* str, int start, int end) {
    char temp;

    // One by one move boundary of substring
    while (start < end) {
        // Swap characters at start and end
        temp = *(str+start);
        *(str+start) = *(str+end);
        *(str+end) = temp;

        // Move boundary one step forward for next iteration
        start++;
        end--;
    }
}

// Function to print a string in reverse order
void printReverse(char* str) {
    int length = strlen(str);

    // Call reverseString function to reverse the string
    reverseString(str, 0, length - 1);

    // Print the reversed string
    printf("%s\n", str);
}

// Recursive function to calculate factorial of a number
int factorial(int n) {
    if (n == 0 || n == 1)
        return 1;
    else
        return n * factorial(n - 1);
}

int main() {
    // Test reverseString function
    char str1[] = "Hello World";
    printf("Original string: %s\n", str1);
    printReverse(str1);

    // Test factorial function
    int num = 5;
    printf("Factorial of %d is: %d\n", num, factorial(num));

    return 0;
}