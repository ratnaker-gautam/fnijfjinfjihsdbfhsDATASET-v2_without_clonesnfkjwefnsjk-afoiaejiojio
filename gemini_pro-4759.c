//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max (inclusive)
int random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Function to generate a random fortune
char *generate_fortune() {
    // Array of possible fortunes
    char *fortunes[] = {
        "You will find happiness and success in all that you do.",
        "Your future is bright and full of possibilities.",
        "You have the power to achieve anything you set your mind to.",
        "Believe in yourself and never give up on your dreams.",
        "The best is yet to come.",
        "You are stronger than you think.",
        "You are capable of great things.",
        "You are loved and supported by those around you.",
        "You are making a difference in the world.",
        "You are on the right path.",
        "You are destined for greatness.",
        "You are a shining star.",
        "You are a beacon of hope.",
        "You are an inspiration to others.",
        "You are a force for good in the world.",
        "You are a blessing to those around you.",
        "You are a gift to the world.",
        "You are a source of joy and happiness.",
        "You are a bringer of peace and love.",
        "You are a healer of hearts.",
        "You are a teacher of wisdom.",
        "You are a leader of people.",
        "You are a champion of justice.",
        "You are a defender of the weak.",
        "You are a fighter for the good.",
        "You are a beacon of light in the darkness.",
        "You are a warrior of spirit.",
        "You are a hero.",
        "You are a legend.",
        "You are a star.",
        "You are a god.",
        "You are a force of nature.",
        "You are the universe.",
        "You are everything."
    };

    // Get a random index into the array
    int index = random_number(0, sizeof(fortunes) / sizeof(char *) - 1);

    // Return the fortune at the random index
    return fortunes[index];
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random fortune
    char *fortune = generate_fortune();

    // Print the fortune to the console
    printf("%s\n", fortune);

    return 0;
}