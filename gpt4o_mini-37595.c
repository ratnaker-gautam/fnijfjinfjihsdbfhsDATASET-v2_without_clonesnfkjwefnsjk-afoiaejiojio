//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

void display_welcome_message() {
    printf("*******************************************\n");
    printf("           Welcome to the Fortune Teller! \n");
    printf("*******************************************\n");
    printf("Once upon a time, your future awaits!\n");
    printf("Let's discover what it holds for you...\n\n");
}

void display_fortune(int fortune_number) {
    switch (fortune_number) {
        case 0:
            printf("🔮 Your future is as bright as a sunny day! ☀️\n");
            break;
        case 1:
            printf("🌈 Great opportunities are around the corner! 🏆\n");
            break;
        case 2:
            printf("🎉 You will meet someone special soon! ❤️\n");
            break;
        case 3:
            printf("🌟 A burst of creativity will inspire you! 🎨\n");
            break;
        case 4:
            printf("🕊️ Peace and tranquility will find you! 😌\n");
            break;
        case 5:
            printf("🎈 A surprise gift is on its way! 🎁\n");
            break;
        case 6:
            printf("🌻 Happiness will bloom in your life soon! 🌼\n");
            break;
        case 7:
            printf("🚀 An exciting adventure is about to begin! ✈️\n");
            break;
        case 8:
            printf("💪 You will achieve your goals and dreams! 🌠\n");
            break;
        case 9:
            printf("🎊 Celebrate your achievements, big or small! 🥳\n");
            break;
        default:
            printf("✨ The stars are shining, guiding your path! 🌌\n");
            break;
    }
}

int main() {
    int fortune_number;
    
    srand(time(NULL)); // Seed the random number generator

    display_welcome_message(); // Display the welcome message
    
    while (1) {
        printf("Press Enter to receive your fortune (or type 'exit' to quit): ");
        char input[10];
        fgets(input, sizeof(input), stdin); // Wait for user input
        
        if (input[0] == 'e' && input[1] == 'x' && input[2] == 'i' && input[3] == 't') {
            printf("Thank you for visiting the Fortune Teller! 🌟 Have a wonderful day! 🌈\n");
            break;
        }
        
        fortune_number = rand() % MAX_FORTUNES; // Generate a random fortune number
        display_fortune(fortune_number); // Display the fortune
        
        printf("\n"); // Add space for readability
    }
    
    return 0;
}