//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THEORIES 10
#define MAX_LENGTH 256

char* theories[] = {
    "Did you know that pigeons are actually government drones used to spy on us?",
    "The moon landing was staged using advanced CGI technology developed by Hollywood!",
    "There's an underground city on Mars inhabited by lizard people controlling Earth!",
    "Every time you blink, you're actually transported to a parallel universe.",
    "The Earth is flat, but the government created a fake globe for educational purposes!",
    "The real reason for the Bermuda Triangle's mysteries? Alien bases lying beneath the waves.",
    "Birds are just the warm-up; squirrels are the true masterminds preparing for their takeover!",
    "Your smartphone is programmed to listen to you at all times, reporting to an AI overlord!",
    "There is a secret cabal of cats plotting to overthrow humanity and take their place!",
    "The Internet is a vast web created by spiders to keep humans distracted from their true purpose!"
};

void print_line(const char* text) {
    printf("----------------------------------------------------------\n");
    printf("%s\n", text);
    printf("----------------------------------------------------------\n");
}

int rand_range(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

char* generate_conspiracy() {
    int index = rand_range(0, NUM_THEORIES - 1);
    return theories[index];
}

void introduction() {
    print_line("WELCOME TO THE RANDOM CONSPIRACY THEORY GENERATOR!");
    print_line("Prepare to have your mind blown with mind-boggling revelations!");
}

int main() {
    srand(time(0));  // Seed random number generator
    introduction();
    
    char input[MAX_LENGTH];

    while (1) {
        printf("Press ENTER to receive your conspiracy theory or type 'exit' to quit: ");
        
        if (fgets(input, sizeof(input), stdin) != NULL) {
            if (input[0] == '\n') {
                char* conspiracy = generate_conspiracy();
                print_line(conspiracy);
            } else if (strncmp(input, "exit", 4) == 0) {
                print_line("Exiting the Conspiracy Theory Generator. Stay woke!");
                break;
            } else {
                print_line("Invalid input. Just press ENTER or type 'exit'!");
            }
        }
    }

    return 0;
}