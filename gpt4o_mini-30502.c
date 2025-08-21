//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_FORTUNE_LENGTH 256
#define NUMBER_OF_FORTUNES 5

void get_fortune(char *fortune) {
    const char *fortunes[NUMBER_OF_FORTUNES] = {
        "Your love life will blossom like the spring flowers.",
        "A chance encounter will lead to a passionate romance.",
        "Do not rush, love will find you when the stars align.",
        "Expect a sweet surprise from someone who adores you.",
        "Your heart will be warmed by the kindness of a stranger."
    };
    
    // Generate a random index
    int index = rand() % NUMBER_OF_FORTUNES;
    strncpy(fortune, fortunes[index], MAX_FORTUNE_LENGTH);
}

int main() {
    char name[MAX_NAME_LENGTH];
    char fortune[MAX_FORTUNE_LENGTH];
    
    // Initialize random seed
    srand(time(NULL));
    
    printf("Welcome to the Romantic Fortune Teller!\n");
    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    
    // Remove the newline character if it's there
    name[strcspn(name, "\n")] = 0; 

    printf("\nAh, dear %s, let me delve into the mysteries of love...\n", name);
    
    // Get a romantic fortune
    get_fortune(fortune);
    
    printf("Your romantic fortune is: \"%s\"\n", fortune);
    printf("\nMay your heart be full and your love be true!\n");
    
    printf("Would you like another fortune? (yes/no): ");
    char response[4];
    
    while(1) {
        fgets(response, sizeof(response), stdin);
        response[strcspn(response, "\n")] = 0; // Remove newline character

        if (strcmp(response, "yes") == 0) {
            get_fortune(fortune);
            printf("Your new romantic fortune is: \"%s\"\n", fortune);
            printf("Would you like another fortune? (yes/no): ");
        } else if (strcmp(response, "no") == 0) {
            printf("Thank you for visiting the Romantic Fortune Teller!\n");
            printf("Keep your heart open, %s.\n", name);
            break;
        } else {
            printf("Please answer with 'yes' or 'no': ");
        }
    }

    return 0;
}