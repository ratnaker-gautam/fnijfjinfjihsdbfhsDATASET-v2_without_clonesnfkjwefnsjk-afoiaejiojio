//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// function prototypes
void generate_fortune(void);
void display_fortune(char *message);

int main(void) {
    srand(time(NULL)); // seed the random number generator with the current time
    
    // loop until the user decides to quit
    while (1) {
        system("clear"); // clear the console
        
        printf("Welcome to the Automated Fortune Teller!\n\n");
        printf("Press ENTER to generate your fortune or type 'quit' to exit.\n");
        char input[100];
        fgets(input, sizeof(input), stdin); // read a line of input from the user
        
        if (strcmp(input, "quit") == 0) { // if the user types "quit", exit the program
            break;
        }
        
        // generate a random fortune and display it
        generate_fortune();
        display_fortune("Your fortune is:");
        
        printf("\nPress ENTER to generate another fortune or type 'quit' to exit.\n");
        fgets(input, sizeof(input), stdin); // read a line of input from the user
    }
    
    return 0;
}

// generates a random fortune and stores it in a buffer
void generate_fortune(void) {
    const char *fortunes[] = {
        "You will meet someone special today.",
        "A great opportunity will come your way.",
        "You will receive good news soon.",
        "A friend will surprise you with a gift.",
        "Your hard work will pay off.",
        "You will overcome a challenge.",
        "A new adventure awaits you.",
        "You will find happiness in unexpected places.",
        "Today is a day for new beginnings.",
        "You will experience a moment of pure joy."
    };
    
    int fortune_index = rand() % sizeof(fortunes) / sizeof(fortunes[0]);
    char fortune_buffer[100];
    sprintf(fortune_buffer, "%s", fortunes[fortune_index]);
}

// displays a fortune on the console
void display_fortune(char *message) {
    printf("%s\n\n", message);
    printf("-------------------------\n");
}