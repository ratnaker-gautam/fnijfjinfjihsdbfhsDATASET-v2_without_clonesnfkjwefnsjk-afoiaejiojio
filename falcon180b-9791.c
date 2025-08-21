//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_LENGTH 80

// Function prototypes
void generate_fortune(char* fortune);
void print_fortune(char* fortune);

int main() {
    srand(time(NULL));

    char* fortunes[MAX_FORTUNES];
    int num_fortunes = 0;

    // Generate some fortunes
    fortunes[num_fortunes++] = "You will meet a tall, dark stranger.";
    fortunes[num_fortunes++] = "A great opportunity awaits you.";
    fortunes[num_fortunes++] = "Beware of the Ides of March.";
    fortunes[num_fortunes++] = "You will find true love within the week.";
    fortunes[num_fortunes++] = "A financial windfall is in your future.";
    fortunes[num_fortunes++] = "Don't count your chickens before they hatch.";
    fortunes[num_fortunes++] = "You will travel to exotic places.";
    fortunes[num_fortunes++] = "A friend in need is a friend indeed.";
    fortunes[num_fortunes++] = "All that glitters is not gold.";
    fortunes[num_fortunes++] = "You will live a long and prosperous life.";

    // Print a random fortune
    int index = rand() % num_fortunes;
    printf("Your fortune: %s\n", fortunes[index]);

    return 0;
}

// Function to generate a random fortune
void generate_fortune(char* fortune) {
    int length = rand() % MAX_LENGTH + 1;
    fortune[0] = '\0';

    for (int i = 0; i < length; i++) {
        fortune[i] = 'A' + rand() % 26;
    }
}

// Function to print a fortune with fancy formatting
void print_fortune(char* fortune) {
    printf("\n");
    printf("---------------------------------\n");
    printf("|                                |\n");
    printf("|      Your Fortune              |\n");
    printf("|                                |\n");
    printf("---------------------------------\n");

    int length = strlen(fortune);
    int padding = (MAX_LENGTH - length) / 2;

    for (int i = 0; i < padding; i++) {
        printf(" ");
    }

    printf("%s\n", fortune);

    for (int i = 0; i < padding; i++) {
        printf(" ");
    }

    printf("---------------------------------\n");
    printf("\n");
}