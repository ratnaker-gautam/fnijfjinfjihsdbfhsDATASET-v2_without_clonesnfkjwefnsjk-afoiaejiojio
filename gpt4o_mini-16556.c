//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define BUFFER_SIZE 256

void display_instructions() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Type your name and see what the future holds for you!\n");
    printf("Type 'exit' to leave the program at any time.\n\n");
}

void read_name(char *name) {
    printf("Please enter your name: ");
    fgets(name, BUFFER_SIZE, stdin);
    // Remove newline character if present
    name[strcspn(name, "\n")] = 0;
}

void generate_fortune() {
    const char *fortunes[MAX_FORTUNES] = {
        "You will have a great day today!",
        "Expect a pleasant surprise in the near future.",
        "Your hard work will soon pay off.",
        "A friend will contact you with good news.",
        "Adventure awaits you this week!",
        "You will meet someone special very soon.",
        "Your future is bright; follow your dreams.",
        "Patience is a virtue; good things are coming.",
        "You will discover a hidden talent.",
        "Change is coming; embrace it!"
    };

    srand(time(NULL)); // Seed for random number generation
    int random_index = rand() % MAX_FORTUNES;
    printf("Your fortune: %s\n", fortunes[random_index]);
}

int main() {
    char name[BUFFER_SIZE];

    display_instructions();

    while (1) {
        read_name(name);
        
        if (strcmp(name, "exit") == 0) {
            printf("Thank you for visiting the Automated Fortune Teller! Goodbye!\n");
            break; // Exit the program
        }
        
        printf("Hello, %s! ", name);
        generate_fortune();
        
        printf("\nWould you like to know your fortune again? (yes/no): ");
        char response[BUFFER_SIZE];
        fgets(response, BUFFER_SIZE, stdin);
        response[strcspn(response, "\n")] = 0; // Remove newline character

        if (strcmp(response, "no") == 0) {
            printf("Thank you for visiting the Automated Fortune Teller! Goodbye!\n");
            break; // Exit the program
        } else if (strcmp(response, "yes") != 0) {
            printf("Invalid response. Please type 'yes' or 'no'.\n");
        }
    }

    return 0;
}