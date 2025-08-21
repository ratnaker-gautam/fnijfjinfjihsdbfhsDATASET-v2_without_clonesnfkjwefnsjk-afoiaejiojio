//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

void print_welcome();
void print_fortunes();
void random_fortune(char *fortune);

char *fortunes[MAX_FORTUNES] = {
    "You will find a hidden treasure.",
    "A stranger will become your greatest ally.",
    "Your dreams will soon become a reality.",
    "A letter from afar will bring good news.",
    "Adventure awaits you in the coming days.",
    "You will make a choice that changes your life.",
    "Fortune favors the brave—be bold!",
    "Someone you know needs your help.",
    "A new opportunity will present itself—take it!",
    "Trust your instincts; they will guide you."
};

int main() {
    char fortune[MAX_LENGTH];
    
    print_welcome();
    
    while (1) {
        printf("\nSeek your fortune? (yes/no): ");
        char response[10];
        fgets(response, sizeof(response), stdin);
        response[strcspn(response, "\n")] = 0; // Remove new line character
        
        if (strcmp(response, "yes") == 0) {
            random_fortune(fortune);
            printf("Your fortune: %s\n", fortune);
        } else if (strcmp(response, "no") == 0) {
            printf("May the stars guide you!\n");
            break;
        } else {
            printf("Unclear response, seek clarity! (Enter 'yes' or 'no')\n");
        }
    }
    
    return 0;
}

void print_welcome() {
    printf("*******************************\n");
    printf("** Welcome to the Fortune Teller **\n");
    printf("*******************************\n");
    printf("Whisper your desires and reveal your future...\n");
}

void random_fortune(char *fortune) {
    srand(time(NULL)); // Seed random number generator
    int index = rand() % MAX_FORTUNES; // Generate random index
    strncpy(fortune, fortunes[index], MAX_LENGTH); // Copy fate into the fortune variable
}