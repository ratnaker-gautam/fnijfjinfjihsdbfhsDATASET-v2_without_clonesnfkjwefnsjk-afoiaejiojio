//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNE 100

// Fortune cookies
char *fortunes[MAX_FORTUNE] = {
    "You will find happiness in unexpected places.",
    "A pleasant surprise is waiting for you.",
    "Your hard work will pay off soon.",
    "You will meet someone special today.",
    "A new opportunity will present itself to you.",
    "You are destined for greatness.",
    "Success is within your reach.",
    "Your dreams are about to come true.",
    "You have a bright future ahead of you.",
    "You will receive good news soon.",
    "You will experience a moment of pure joy.",
    "Your kindness will be rewarded.",
    "You will find love when you least expect it.",
    "You are on the right path.",
    "You have the power to change your life.",
    "You will overcome any obstacles in your way.",
    "You are stronger than you realize.",
    "You will achieve your goals.",
    "You will be blessed with good health.",
    "You will be surrounded by positive energy.",
    "You will have a successful career.",
    "You will live a long and happy life.",
    "You will travel to exotic places.",
    "You will have a happy family.",
    "You will have many loyal friends.",
    "You will be financially stable.",
    "You will have a peaceful mind.",
    "You will have a comfortable home.",
    "You will be respected by others.",
    "You will be admired for your talents.",
    "You will be remembered for your kindness.",
    "You will be loved for who you are.",
};

int main() {
    srand(time(NULL));
    int fortune = rand() % MAX_FORTUNE;

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I have a special fortune for you:\n\n");
    printf("%s\n", fortunes[fortune]);

    return 0;
}