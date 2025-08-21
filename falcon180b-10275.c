//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNE 100

// Fortune structure
typedef struct {
    char text[80];
    int length;
} Fortune;

// Function prototypes
void generate_fortune(Fortune* fortune);
void print_fortune(Fortune* fortune);

int main() {
    Fortune my_fortune;

    // Seed the random number generator
    srand(time(NULL));

    // Generate a random fortune
    generate_fortune(&my_fortune);

    // Print the fortune
    printf("Your fortune:\n");
    print_fortune(&my_fortune);

    return 0;
}

// Generates a random fortune
void generate_fortune(Fortune* fortune) {
    // Array of possible fortunes
    char* fortunes[] = {
        "You will find true love in the near future.",
        "A great opportunity is coming your way.",
        "You will experience a period of good fortune.",
        "Your hard work will soon pay off.",
        "A friend will offer you valuable advice.",
        "You will overcome a challenge that has been troubling you.",
        "A pleasant surprise awaits you in the coming days.",
        "You will receive unexpected good news.",
        "A new adventure is on the horizon for you.",
        "You will discover a hidden talent or skill."
    };

    // Choose a random fortune
    int index = rand() % 10;
    strncpy(fortune->text, fortunes[index], sizeof(fortune->text));
    fortune->length = strlen(fortune->text);
}

// Prints a fortune with fancy formatting
void print_fortune(Fortune* fortune) {
    printf("-------------------------\n");
    printf("| %s |\n", fortune->text);
    printf("-------------------------\n");
}