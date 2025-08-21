//Falcon2-11B DATASET v1.0 Category: Syntax parsing ; Style: ultraprecise
#include <stdio.h>
#include <string.h>

int main() {
    // Define a function to parse a string into an array of integers
    int* parseIntArray(char* str) {
        // Initialize variables
        int numElements = 0;
        int i = 0;
        int* array = NULL;

        // Iterate over each character in the string
        while (str[i]!= '\0') {
            // If the character is a digit, increment the number of elements
            if (str[i] >= '0' && str[i] <= '9') {
                numElements++;
            }
            // If the character is a separator, reset the number of elements to 0
            else if (str[i] == ',') {
                numElements = 0;
            }
            // If the character is a closing parenthesis, exit the loop
            else if (str[i] == ')') {
                break;
            }
            // If the character is a digit, convert it to an integer and add it to the array
            else if (str[i] >= '0' && str[i] <= '9') {
                array[numElements] = str[i] - '0';
                numElements++;
            }
            // Move to the next character
            i++;
        }

        // Check if the number of elements is valid
        if (numElements > 0) {
            // Allocate memory for the array
            array = (int*) malloc(numElements * sizeof(int));
            // Copy the elements to the array
            for (i = 0; i < numElements; i++) {
                array[i] = str[i] - '0';
            }
        }

        return array;
    }

    char str[] = "1,2,3)";
    int* array = parseIntArray(str);

    // Print the array
    for (int i = 0; i < 3; i++) {
        printf("%d, ", array[i]);
    }

    // Free the memory
    free(array);

    return 0;
}