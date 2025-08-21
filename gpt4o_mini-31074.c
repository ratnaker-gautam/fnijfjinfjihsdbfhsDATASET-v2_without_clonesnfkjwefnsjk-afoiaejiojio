//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

void display_welcome_message() {
    printf("===================================\n");
    printf("      Welcome to the Fortune     \n");
    printf("           Teller Program!       \n");
    printf("===================================\n");
    printf("Ask a question in your mind...\n");
    printf("And press enter to receive your fortune!\n\n");
}

void display_fortune(int fortune_index) {
    char *fortunes[MAX_FORTUNES] = {
        "You will find unexpected joy in an old hobby!",
        "A thrilling adventure is in your near future!",
        "Beware of hidden dangers lurking in shadows.",
        "Success is on the horizon, embrace it!",
        "An opportunity will present itself soon.",
        "Love is in the air; keep your heart open.",
        "You will soon meet someone who will change your life!",
        "Some important decisions are ahead, choose wisely!",
        "Your hard work will pay off, stay the course!",
        "Expect the unexpected - something wonderful is coming!"
    };

    printf("Your fortune: %s\n", fortunes[fortune_index]);
}

int main() {
    char temp;
    int fortune_index;

    // Initialize random number generator
    srand(time(NULL));

    display_welcome_message();

    // Wait for user input
    printf("Press ENTER to receive your fortune...");
    while ((temp = getchar()) != '\n');

    // Generate random fortune index
    fortune_index = rand() % MAX_FORTUNES;

    // Display the fortune
    display_fortune(fortune_index);

    printf("\n===================================\n");
    printf("      Thank you for visiting!     \n");
    printf("           Until next time!       \n");
    printf("===================================\n");
    
    return 0;
}