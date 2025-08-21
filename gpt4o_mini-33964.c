//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

// Structure to hold fortunes
typedef struct {
    char fortune[MAX_LENGTH];
} Fortune;

// Function prototypes
void initializeFortunes(Fortune fortunes[]);
void displayFortune(Fortune fortune);
int getRandomIndex(int max);
void userInput(char *name, int *age);

int main() {
    Fortune fortunes[MAX_FORTUNES];
    char name[50];
    int age = 0;
    
    srand(time(NULL)); // Seed the random number generator
    initializeFortunes(fortunes);
    
    printf("Welcome to the Future-Proof Automated Fortune Teller!\n");
    
    // Get user's name and age
    userInput(name, &age);
    
    printf("\nHello %s, aged %d. Let's see what the future holds for you...\n", name, age);
    
    // Display a random fortune
    int randomIndex = getRandomIndex(MAX_FORTUNES);
    displayFortune(fortunes[randomIndex]);
    
    printf("\nThank you for visiting the Fortune Teller!\n");
    
    return 0;
}

// Function to initialize fortunes
void initializeFortunes(Fortune fortunes[]) {
    strcpy(fortunes[0].fortune, "You will find happiness in unexpected places.");
    strcpy(fortunes[1].fortune, "Adventure awaits you. Embrace it!");
    strcpy(fortunes[2].fortune, "A thrilling time is in your near future.");
    strcpy(fortunes[3].fortune, "You will soon discover an abundance of opportunities.");
    strcpy(fortunes[4].fortune, "Fortune favors the brave.");
    strcpy(fortunes[5].fortune, "Your hard work will soon pay off.");
    strcpy(fortunes[6].fortune, "Love is around the corner.");
    strcpy(fortunes[7].fortune, "A pleasant surprise is visiting you soon.");
    strcpy(fortunes[8].fortune, "You will make an important decision in the next few days.");
    strcpy(fortunes[9].fortune, "Keep an open mind; the universe has a nice surprise for you.");
}

// Function to display fortune
void displayFortune(Fortune fortune) {
    printf("Your fortune: %s\n", fortune.fortune);
}

// Function to get a random index
int getRandomIndex(int max) {
    return rand() % max;
}

// Function to get user input
void userInput(char *name, int *age) {
    printf("Please enter your name: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove trailing newline

    printf("Please enter your age: ");
    scanf("%d", age);
    getchar(); // Consume the leftover newline character
}