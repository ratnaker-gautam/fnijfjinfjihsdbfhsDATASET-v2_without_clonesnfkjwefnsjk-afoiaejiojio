//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 10

void print_fortune(const char *fortune) {
    printf("Your fortune: %s\n", fortune);
}

void display_fortune() {
    const char *fortunes[NUM_FORTUNES] = {
        "You will find a hidden talent soon.",
        "A mysterious figure will enter your life.",
        "Your hard work will soon pay off.",
        "An old friend will reconnect with you.",
        "Adventure awaits you just around the corner.",
        "You will achieve a great accomplishment.",
        "A small offer will bring great rewards.",
        "Trust your instincts; they won’t lead you astray.",
        "A significant change is on its way.",
        "Your creativity will shine bright in the coming days."
    };
    
    int random_index = rand() % NUM_FORTUNES;
    print_fortune(fortunes[random_index]);
}

int main() {
    // Seed the RNG for different results each time
    srand(time(NULL));

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Type 'exit' to quit at any time.\n");

    char input[10];

    while (1) {
        printf("Press Enter to receive your fortune: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Check if the user wants to exit
        if (input[0] == '\n') {
            display_fortune();
        }
        else if (strncmp(input, "exit", 4) == 0) {
            printf("Thank you for using the Automated Fortune Teller. Goodbye!\n");
            break;
        }
        else {
            printf("Unrecognized input. Please just press Enter or type 'exit'.\n");
        }
    }

    return 0;
}