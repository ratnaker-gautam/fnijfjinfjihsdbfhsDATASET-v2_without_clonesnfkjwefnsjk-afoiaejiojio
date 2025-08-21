//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a random color code
void print_color() {
    int r = rand_num(0, 255);
    int g = rand_num(0, 255);
    int b = rand_num(0, 255);
    printf("#%02x%02x%02x\n", r, g, b);
}

// Function to print a random shape
void print_shape() {
    int shape = rand_num(1, 4);

    switch(shape) {
        case 1:
            printf("*\n");
            break;
        case 2:
            printf("O\n");
            break;
        case 3:
            printf("+-\n");
            break;
        case 4:
            printf("X\n");
            break;
    }
}

// Function to print a random line of text
void print_text() {
    int len = rand_num(10, 50);
    char text[len];

    for(int i = 0; i < len; i++) {
        text[i] = rand_num('a', 'z') + rand_num('A', 'Z') - 2 * 'a';
    }

    printf("%s\n", text);
}

int main() {
    srand(time(NULL));

    // Print a random color code
    print_color();

    // Print a random shape
    print_shape();

    // Print a random line of text
    print_text();

    return 0;
}