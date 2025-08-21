//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PI 3.14159

// Function to generate a random number between 1 and 10
int random_number(void) {
    return (rand() % 10) + 1;
}

// Function to print a star pattern
void print_star(int num_stars) {
    for (int i = 1; i <= num_stars; i++) {
        printf("*");
    }
    printf("\n");
}

// Function to print a rainbow pattern
void print_rainbow(int num_colors) {
    for (int i = 0; i < num_colors; i++) {
        printf("🌈");
    }
    printf("\n");
}

// Function to print a poem
void print_poem(char *poem) {
    printf("%s\n", poem);
}

int main() {
    // Generate a random number of stars and rainbow colors
    int num_stars = random_number();
    int num_colors = random_number();

    // Print a star pattern and a rainbow pattern
    print_star(num_stars);
    print_rainbow(num_colors);

    // Print a poem
    char poem[] = "The stars shine bright in the night sky, \
                   A rainbow of colors, a beauty to see, \
                   A poem to inspire, a dream to chase, \
                   The world is full of wonder, so let's embrace.";
    print_poem(poem);

    return 0;
}