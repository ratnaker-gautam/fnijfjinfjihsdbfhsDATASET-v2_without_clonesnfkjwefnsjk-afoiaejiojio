//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

// Function to set nth bit of a number
void set_bit(int *num, int pos) {
    *num |= (1 << pos);
}

// Function to clear nth bit of a number
void clear_bit(int *num, int pos) {
    *num &= ~(1 << pos);
}

// Function to toggle nth bit of a number
void toggle_bit(int *num, int pos) {
    *num ^= (1 << pos);
}

// Function to check if nth bit of a number is set or not
int check_bit(int num, int pos) {
    return (num & (1 << pos))!= 0;
}

// Main function
int main() {
    int num = 0;

    // Setting 3rd bit of num
    set_bit(&num, 2);

    // Printing num after setting 3rd bit
    printf("After setting 3rd bit: %d\n", num);

    // Clearing 3rd bit of num
    clear_bit(&num, 2);

    // Printing num after clearing 3rd bit
    printf("After clearing 3rd bit: %d\n", num);

    // Toggling 3rd bit of num
    toggle_bit(&num, 2);

    // Printing num after toggling 3rd bit
    printf("After toggling 3rd bit: %d\n", num);

    // Checking if 3rd bit of num is set or not
    if (check_bit(num, 2)) {
        printf("3rd bit is set\n");
    } else {
        printf("3rd bit is not set\n");
    }

    return 0;
}