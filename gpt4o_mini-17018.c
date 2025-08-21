//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define BUFFER_SIZE 100

void print_fortune(const char *fortune) {
    printf("\nYour fortune: %s\n", fortune);
}

void display_fortunes(const char *fortunes[], int size) {
    printf("\nAvailable fortunes:\n");
    for (int i = 0; i < size; i++) {
        printf("%d: %s\n", i + 1, fortunes[i]);
    }
}

int main() {
    const char *fortunes[MAX_FORTUNES] = {
        "You will find happiness in unexpected places.",
        "A great opportunity is on the horizon.",
        "Mystery surrounds your love life.",
        "An old friend will re-enter your life.",
        "Stay positive; good things are coming.",
        "Travel is in your future.",
        "An adventure will soon unfold.",
        "Your hard work will pay off.",
        "Expect a pleasant surprise.",
        "You will learn something new that changes your perspective."
    };
    
    char choice[BUFFER_SIZE];
    int random_index;
    
    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Automated Fortune Teller!\n");
    
    do {
        random_index = rand() % MAX_FORTUNES;

        print_fortune(fortunes[random_index]);
        
        printf("Do you want to hear another fortune? (yes/no): ");
        fgets(choice, BUFFER_SIZE, stdin);
        
        // Remove newline character
        choice[strcspn(choice, "\n")] = 0;

    } while (choice[0] == 'y' || choice[0] == 'Y');
    
    printf("Thank you for visiting the Automated Fortune Teller. Goodbye!\n");
    return 0;
}