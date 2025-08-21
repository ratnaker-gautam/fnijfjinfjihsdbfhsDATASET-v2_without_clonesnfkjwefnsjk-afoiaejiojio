//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Fortune structure
typedef struct {
    char name[50];
    char fortune[100];
} Fortune;

// Function to generate a random number
int randomNumberGenerator(int limit) {
    srand(time(NULL));
    return rand() % limit;
}

// Function to create a fortune based on the user's name length
void createFortune(Fortune* fortune, int nameLength) {
    // Example fortunes
    char fortunes[5][100] = {
        "Your future is bright, like the sun in the sky.",
        "The stars align in your favor, success is yours.",
        "Your hard work will pay off, good things are coming.",
        "The universe conspires to bring you joy and happiness.",
        "Your journey may be difficult, but the reward is worth it."
    };

    // Set the fortune based on the name length
    if (nameLength <= 5) {
        strcpy(fortune->fortune, fortunes[0]);
    } else if (nameLength <= 10) {
        strcpy(fortune->fortune, fortunes[1]);
    } else if (nameLength <= 15) {
        strcpy(fortune->fortune, fortunes[2]);
    } else if (nameLength <= 20) {
        strcpy(fortune->fortune, fortunes[3]);
    } else {
        strcpy(fortune->fortune, fortunes[4]);
    }
}

int main() {
    // Variables
    int nameLength;
    Fortune userFortune;

    // Get user's name and calculate name length
    printf("Please enter your name: ");
    fgets(userFortune.name, sizeof(userFortune.name), stdin);
    nameLength = strlen(userFortune.name);
    userFortune.name[strcspn(userFortune.name, "\n")] = '\0'; // Remove newline character

    // Create fortune based on name length
    createFortune(&userFortune, nameLength);

    // Print fortune
    printf("\nYour fortune, %s:\n", userFortune.name);
    printf("%s\n", userFortune.fortune);

    // Generate a random number and print a corresponding message
    int randomNumber = randomNumberGenerator(10);
    switch (randomNumber) {
        case 0:
            printf("Your lucky number is: 7\n");
            break;
        case 1:
            printf("Your lucky color is: Blue\n");
            break;
        case 2:
            printf("Your lucky animal is: Elephant\n");
            break;
        case 3:
            printf("Your lucky day is: Tuesday\n");
            break;
        case 4:
            printf("Your lucky month is: May\n");
            break;
        case 5:
            printf("Your lucky gemstone is: Emerald\n");
            break;
        case 6:
            printf("Your lucky plant is: Rose\n");
            break;
        case 7:
            printf("Your lucky number is: 8\n");
            break;
        case 8:
            printf("Your lucky color is: Red\n");
            break;
        case 9:
            printf("Your lucky animal is: Tiger\n");
            break;
    }

    return 0;
}