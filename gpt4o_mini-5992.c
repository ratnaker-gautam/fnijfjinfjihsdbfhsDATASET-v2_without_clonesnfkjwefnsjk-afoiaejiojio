//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_NAME_LENGTH 50
#define MAX_QUESTION_LENGTH 100

// Function declarations
void getUserInput(char* name, char* question);
void generateFortune(char* fortune);
void printFortune(const char* name, const char* question, const char* fortune);

int main() {
    srand(time(NULL)); // Seed the random number generator

    char name[MAX_NAME_LENGTH];
    char question[MAX_QUESTION_LENGTH];
    char fortune[256]; // Store the fortune string

    getUserInput(name, question);
    generateFortune(fortune);
    printFortune(name, question, fortune);

    return 0;
}

// Function to get user input
void getUserInput(char* name, char* question) {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character

    printf("Now, ask a question: ");
    fgets(question, MAX_QUESTION_LENGTH, stdin);
    question[strcspn(question, "\n")] = 0; // Remove newline character
}

// Function to generate a random fortune
void generateFortune(char* fortune) {
    const char* fortunes[MAX_FORTUNES] = {
        "You will find happiness in unexpected places.",
        "A great opportunity is coming your way.",
        "Believe in yourself and all will be well.",
        "You will soon meet a person who will change your life.",
        "Good fortune will be yours in the coming days.",
        "Adventure awaits you.",
        "You are capable of achieving more than you realize.",
        "Your hard work will soon pay off.",
        "An exciting journey lies ahead of you.",
        "Trust your instincts; they are your best guide."
    };

    int randomIndex = rand() % MAX_FORTUNES; // Pick a random fortune
    strcpy(fortune, fortunes[randomIndex]);
}

// Function to print the fortune
void printFortune(const char* name, const char* question, const char* fortune) {
    printf("\n----------------------------\n");
    printf("Dear %s,\n", name);
    printf("You asked: %s\n", question);
    printf("Your fortune: %s\n", fortune);
    printf("----------------------------\n");
    printf("Thank you for visiting the Automated Fortune Teller!\n");
}