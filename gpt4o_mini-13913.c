//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_INPUT_LENGTH 100

char* fortunes[] = {
    "You will find a hidden talent today.",
    "A great opportunity will arise, seize it.",
    "Someone is thinking of you right now.",
    "Today is a good day for new beginnings.",
    "Expect a pleasant surprise very soon.",
    "Your hard work will soon pay off.",
    "Be cautious of new friendships.",
    "You will encounter a stranger who needs help.",
    "A dream of yours will soon turn into reality.",
    "The answer lies within yourself, trust your instincts."
};

void greetUser();
void askQuestions();
void displayFortune(int fortuneIndex);

int main() {
    srand(time(NULL)); // Seed the random number generator
    greetUser();
    askQuestions();
    
    // Generate a random fortune index
    int fortuneIndex = rand() % MAX_FORTUNES;
    displayFortune(fortuneIndex);
    
    return 0;
}

void greetUser() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I can provide insights into your day. Just answer a few questions.\n\n");
}

void askQuestions() {
    char input[MAX_INPUT_LENGTH];

    printf("Question 1: What color do you feel represents your mood today?\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove the newline character
    printf("Interesting choice! You said: %s\n\n", input);

    printf("Question 2: Name one thing you are looking forward to this week.\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character
    printf("That sounds exciting! You mentioned: %s\n\n", input);

    printf("Question 3: If you could be any animal, which one would you be?\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character
    printf("What a choice! You would be a: %s\n\n", input);
}

void displayFortune(int fortuneIndex) {
    printf("Your fortune for today is:\n");
    printf("**********************************\n");
    printf("%s\n", fortunes[fortuneIndex]);
    printf("**********************************\n");
    printf("Thank you for using the Automated Fortune Teller!\n");
}