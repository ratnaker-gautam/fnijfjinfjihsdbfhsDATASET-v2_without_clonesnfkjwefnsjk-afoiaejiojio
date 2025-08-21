//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_FORTUNE_LENGTH 200
#define NUM_FORTUNES 10

// A structure to hold a fortune
typedef struct {
    char fortune[MAX_FORTUNE_LENGTH];
} Fortune;

// Function prototypes
void print_welcome();
void get_user_info(char *name, char *birthdate);
void generate_fortune(Fortune *fortunes);

int main() {
    // Seed random number generator
    srand(time(0));

    // Print welcome message
    print_welcome();

    // Get user information
    char name[MAX_NAME_LENGTH];
    char birthdate[11]; // format: YYYY-MM-DD
    get_user_info(name, birthdate);

    // Fortune array
    Fortune fortunes[NUM_FORTUNES] = {
        {"You will find great joy in unexpected places."},
        {"A new adventure awaits you very soon."},
        {"Your skills will lead you to success."},
        {"A mysterious stranger will bring you good news."},
        {"The stars are aligned in your favor this week."},
        {"You will receive a gift from someone close."},
        {"Now is the time to take a leap of faith."},
        {"A short trip will bring you delight and relaxation."},
        {"Your hard work will soon pay off."},
        {"Expect to make a new friend who shares your passions."}
    };

    // Generate and display fortune
    generate_fortune(fortunes);

    // End program
    printf("Thank you for visiting the Automated Fortune Teller!\n");
    return 0;
}

void print_welcome() {
    printf("********************************************\n");
    printf("*          Welcome to Fortune Teller!     *\n");
    printf("********************************************\n");
    printf("* This program reveals a unique fortune   *\n");
    printf("* based on your name and birth date.      *\n");
    printf("********************************************\n\n");
}

void get_user_info(char *name, char *birthdate) {
    printf("Please enter your name (max %d characters): ", MAX_NAME_LENGTH - 1);
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character from input

    printf("Enter your birth date (YYYY-MM-DD): ");
    fgets(birthdate, 11, stdin);
    birthdate[strcspn(birthdate, "\n")] = 0; // Remove newline character from input

    // Basic validation of birthdate format
    if (strlen(birthdate) != 10 || birthdate[4] != '-' || birthdate[7] != '-') {
        printf("Invalid date format, please use YYYY-MM-DD\n");
        exit(1);
    }
}

void generate_fortune(Fortune *fortunes) {
    // Generate a random index
    int index = rand() % NUM_FORTUNES;

    // Display the fortune
    printf("\nYour fortune is: \"%s\"\n", fortunes[index].fortune);
}