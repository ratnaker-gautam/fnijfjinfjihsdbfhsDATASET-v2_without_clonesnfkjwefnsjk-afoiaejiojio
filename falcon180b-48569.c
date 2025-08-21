//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 50

char *fortunes[NUM_FORTUNES] = {
    "You will have a great day today!",
    "Success is just around the corner for you.",
    "Good things come to those who wait.",
    "Your hard work will pay off soon.",
    "You will meet someone special today.",
    "A new opportunity is coming your way.",
    "Don't give up, keep pushing forward.",
    "Believe in yourself and all that you are.",
    "You are capable of achieving greatness.",
    "Your future is bright and full of possibilities.",
    "You will overcome any obstacles in your path.",
    "You are destined for great things.",
    "Your dreams will soon become a reality.",
    "You have the power to create your own destiny.",
    "Stay positive and good things will happen.",
    "You are stronger than you realize.",
    "You will find happiness and fulfillment in life.",
    "You are loved and appreciated by those around you.",
    "You have the ability to inspire others.",
    "Your creativity will take you far in life.",
    "You are a natural leader and will achieve great success.",
    "Your kindness and generosity will be rewarded.",
    "You have a bright and shining future ahead of you.",
    "You are a unique and special individual.",
    "You will make a positive impact on the world around you.",
    "You have the power to change your life for the better.",
    "Your hard work and dedication will pay off in the end.",
    "You are a survivor and will overcome any challenges you face.",
    "You have a strong and resilient spirit.",
    "You will find peace and contentment in your life.",
    "You are a valuable and important member of society.",
    "You have the power to create your own happiness.",
    "You are a gifted and talented individual.",
    "You will achieve great success in your career.",
    "You are a true friend and will always have love and support in your life.",
    "You have the power to heal and help others.",
    "You are a beautiful and amazing person, inside and out.",
    "You will find love and happiness in your personal life.",
    "You are a wise and knowledgeable person.",
    "You will have a long and fulfilling life.",
    "You are a survivor and will overcome any obstacles you face.",
    "You have the power to create your own destiny.",
    "You are a unique and special individual.",
    "You will make a positive impact on the world around you."
};

int main() {
    srand(time(NULL));
    int fortuneIndex = rand() % NUM_FORTUNES;

    printf("Your fortune is: %s\n", fortunes[fortuneIndex]);

    return 0;
}