//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: enthusiastic
// Periodic Table Quiz

#include <stdio.h>
#include <stdlib.h>

// Define the periodic table array
int pt[118] = {
    // Group 1 - alkali metals
    1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21,

    // Group 2 - alkaline earth metals
    2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22,

    // Group 17 - halogens
    19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39,

    // Group 18 - noble gases
    2, 10, 18, 36, 54, 86, 118,

    // Group 19 - transition metals
    23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33,

    // Group 20 - transition metals
    35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45,

    // Group 21 - transition metals
    47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57,

    // Group 22 - transition metals
    81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91,

    // Group 23 - inner transition metals
    93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103,

    // Group 24 - inner transition metals
    105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115,

    // Group 25 - inner transition metals
    117, 118
};

// Function to get the element name from the periodic table
char get_element_name(int atomic_number) {
    for (int i = 0; i < 118; i++) {
        if (pt[i] == atomic_number) {
            return pt[i - 1];
        }
    }

    return 'N';
}

// Main function
int main() {
    // Get the element name for atomic number 12
    char element_name = get_element_name(12);

    // Print the element name
    printf("The element name for atomic number 12 is: %c\n", element_name);

    return 0;
}