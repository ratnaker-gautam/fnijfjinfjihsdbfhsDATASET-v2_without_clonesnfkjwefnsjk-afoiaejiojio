//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

// Function prototypes
void display_intro();
void get_user_name(char *name);
void display_fortune(int fortune_index);
void wait_for_enter();

int main() {
    char user_name[50];
    int fortune_index;

    // Seed the random number generator
    srand(time(NULL));

    // Display an introductory message
    display_intro();

    // Get user name
    get_user_name(user_name);

    // Randomly select a fortune index
    fortune_index = rand() % MAX_FORTUNES;

    // Display the fortune
    printf("\n%s, your fortune is:\n", user_name);
    display_fortune(fortune_index);

    // Wait for user to press Enter before exiting
    wait_for_enter();

    return 0;
}

void display_intro() {
    printf("**********************************************\n");
    printf("*                                            *\n");
    printf("*      Welcome to the Automated Fortune      *\n");
    printf("*                  Teller                    *\n");
    printf("*                                            *\n");
    printf("**********************************************\n");
    printf("Prepare to unlock the secrets of your future!\n\n");
}

void get_user_name(char *name) {
    printf("Please enter your name: ");
    fgets(name, 50, stdin);
    
    // Remove newline character from fgets
    name[strcspn(name, "\n")] = 0;  
}

void display_fortune(int fortune_index) {
    const char *fortunes[MAX_FORTUNES] = {
        "You will find great success in your career.",
        "A friendly face will bring you happiness today.",
        "You will discover a hidden talent within yourself.",
        "Adventure awaits you just around the corner.",
        "You will soon meet someone who changes your life.",
        "Your hard work will soon pay off in unexpected ways.",
        "A current challenge will help you grow stronger.",
        "Good news is just around the corner for you.",
        "It is the perfect time to start a new project.",
        "Your kindness will be repaid tenfold."
    };

    printf("%s\n", fortunes[fortune_index]);
}

void wait_for_enter() {
    printf("\nPress Enter to exit...");
    while (getchar() != '\n') {
        // Wait until user presses Enter
    }
}