//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Function to print a happy face
void print_happy_face() {
    printf(":)");
}

// Function to print a sad face
void print_sad_face() {
    printf(":(");
}

// Function to print a surprised face
void print_surprised_face() {
    printf(":\\");
}

// Function to print a scared face
void print_scared_face() {
    printf(";O");
}

// Function to print a winking face
void print_winking_face() {
    printf(";-)");
}

// Function to print a kissing face
void print_kissing_face() {
    printf(";*)");
}

// Function to print a heart
void print_heart() {
    printf("<3");
}

// Function to print a rainbow
void print_rainbow() {
    printf("(\\033[91mRainbow:\\033[0m\n");
    for (int i = 0; i < 7; i++) {
        printf("(\\033[92m%d:\\033[0m", i + 1);
        print_heart();
        printf("(\\033[0m\n");
    }
}

// Function to print a happy dance
void print_happy_dance() {
    printf("( o.o )\n( ^ - ^ )\n( /___/ )\n( ≧▽≦ )\n");
}

int main() {
    // Print a happy face
    print_happy_face();

    // Print a sad face
    print_sad_face();

    // Print a surprised face
    print_surprised_face();

    // Print a scared face
    print_scared_face();

    // Print a winking face
    print_winking_face();

    // Print a kissing face
    print_kissing_face();

    // Print a heart
    print_heart();

    // Print a rainbow
    print_rainbow();

    // Print a happy dance
    print_happy_dance();

    return 0;
}