//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printGreeting(const char* name) {
    printf("Hello, %s! Welcome to the Automated Fortune Teller.\n", name);
    printf("I can provide you with some insights about your future.\n");
    printf("Just for fun, of course! Let's see what's in store for you...\n\n");
}

void printFortune() {
    const char* fortunes[] = {
        "You will soon embark on a great adventure. Pack your bags!",
        "Beware of soggy cereal. It could ruin your morning!",
        "A mysterious stranger will change your perspective. Keep an eye out!",
        "Your socks may go missing, but fear not, they'll return one day.",
        "The fortune you seek is in a cup of tea. Sip wisely!",
        "A surprise is just around the corner, but it might be a cat.",
        "Today, your spirit animal is a sloth. Embrace the laziness!",
        "You will find a penny on the ground today. It's a sign of good luck!",
        "Someone will compliment your taste in music. Enjoy the praise!",
        "The next time you eat pizza, it will taste even better than usual!"
    };
    
    int totalFortunes = sizeof(fortunes) / sizeof(fortunes[0]);
    int randomIndex = rand() % totalFortunes;

    printf("Your fortune: %s\n", fortunes[randomIndex]);
}

void askForUserInfo() {
    char name[50];
    char birthDate[11];

    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);
    
    // Removing newline character from the input
    name[strcspn(name, "\n")] = 0; 

    printf("Now, enter your birth date (YYYY-MM-DD): ");
    fgets(birthDate, sizeof(birthDate), stdin);
    
    // Removing newline character from the input
    birthDate[strcspn(birthDate, "\n")] = 0; 

    printGreeting(name);
    printFortune();
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("We will reveal some fun fortunes based on your input.\n\n");
    
    askForUserInfo();
    
    printf("\nThanks for playing! Remember, fortunes are just for fun!\n");
    printf("Come back anytime when you want another glimpse into your future.\n");

    return 0;
}