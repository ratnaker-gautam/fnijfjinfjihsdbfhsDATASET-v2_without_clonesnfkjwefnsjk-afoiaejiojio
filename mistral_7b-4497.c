//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Fortune struct
typedef struct {
    int number;
    char* fortune;
} Fortune;

// Array of fortunes
Fortune fortunes[] = {
    {1, "The future is bright and full of opportunities."},
    {2, "Prepare yourself for a journey of self-discovery."},
    {3, "Good things are on the horizon."},
    {4, "Be open to new experiences and opportunities."},
    {5, "Trust in the universe to guide you."},
    {6, "Your hard work and dedication will pay off."},
    {7, "The stars are aligned in your favor."},
    {8, "A new chapter in your life is beginning."},
    {9, "The universe has a special plan for you."},
    {10, "You have the power to create your own destiny."},
    {11, "The future is uncertain, but you have the strength to face it."},
    {12, "Good things come to those who wait."},
    {13, "Your intuition and instincts will serve you well."},
    {14, "The future is yours to shape."},
    {15, "You will find happiness and success in unexpected places."},
    {16, "The universe is conspiring in your favor."},
    {17, "You have the power to turn your dreams into reality."},
    {18, "The future is full of possibilities."},
    {19, "Take risks and embrace new challenges."},
    {20, "The universe will provide for you."}
};

// Function to generate a random number
int generate_random_number() {
    srand(time(NULL));
    int random_number = rand() % 20;
    return random_number;
}

// Function to print the fortune based on the random number
void print_fortune(int random_number) {
    printf("Your fortune for today:\n");
    printf("%s\n", fortunes[random_number].fortune);
}

int main() {
    int random_number;

    // Initialize random number generator
    srand(time(NULL));

    // Generate a random number
    random_number = generate_random_number();

    // Print the fortune based on the random number
    print_fortune(random_number);

    return 0;
}