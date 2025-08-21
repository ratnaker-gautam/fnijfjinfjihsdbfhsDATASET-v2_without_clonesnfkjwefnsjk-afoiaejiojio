//LLAMA2-13B DATASET v1.0 Category: Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STRING_LENGTH 100
#define MAX_NUMBER_OF_STARS 100

typedef struct {
    char name[MAX_STRING_LENGTH];
    int stars;
} star;

star stars[MAX_NUMBER_OF_STARS];
int number_of_stars = 0;

void add_star(char name[]) {
    if (number_of_stars < MAX_NUMBER_OF_STARS) {
        strcpy(stars[number_of_stars].name, name);
        stars[number_of_stars].stars = 1;
        number_of_stars++;
    }
}

void increase_star(int index) {
    if (index < number_of_stars && index >= 0) {
        stars[index].stars++;
    }
}

void decrease_star(int index) {
    if (index < number_of_stars && index >= 0) {
        stars[index].stars--;
    }
}

void print_stars() {
    for (int i = 0; i < number_of_stars; i++) {
        printf("%s has %d star%s\n", stars[i].name, stars[i].stars,
               (stars[i].stars == 1) ? "" : "s");
    }
}

int main() {
    srand(time(0));

    // Add some stars
    add_star("North Star");
    add_star("South Star");
    add_star("East Star");
    add_star("West Star");

    // Increase and decrease some stars
    increase_star(0);
    decrease_star(1);

    // Print the stars
    print_stars();

    return 0;
}