//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define MAX_CUSTOMERS 100

typedef struct {
    char name[50];
    int fortuneIndex;
} Customer;

void generateFortunes(char fortunes[][256]) {
    strcpy(fortunes[0], "You will have a great day filled with adventure.");
    strcpy(fortunes[1], "A mysterious stranger will enter your life soon.");
    strcpy(fortunes[2], "Your hard work will soon pay off.");
    strcpy(fortunes[3], "A financial opportunity is on the horizon.");
    strcpy(fortunes[4], "Love will find you in the most unexpected places.");
    strcpy(fortunes[5], "You will soon travel to a beautiful location.");
    strcpy(fortunes[6], "Be cautious of new opportunities presented to you.");
    strcpy(fortunes[7], "You will receive some good news in the near future.");
    strcpy(fortunes[8], "Your creativity will lead you to success.");
    strcpy(fortunes[9], "An old friend will reconnect with you.");
}

void printFortune(const char* name, const char* fortune) {
    printf("Greetings, %s! Your fortune is: %s\n", name, fortune);
}

void tellFortunes() {
    char fortunes[MAX_FORTUNES][256];
    generateFortunes(fortunes);

    Customer customers[MAX_CUSTOMERS];
    int customerCount;

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("How many customers would you like to predict fortunes for? ");
    scanf("%d", &customerCount);

    if (customerCount < 1 || customerCount > MAX_CUSTOMERS) {
        printf("Invalid number of customers. Please enter a number between 1 and %d.\n", MAX_CUSTOMERS);
        return;
    }

    for (int i = 0; i < customerCount; i++) {
        printf("Enter the name of customer %d: ", i + 1);
        scanf("%s", customers[i].name);
        customers[i].fortuneIndex = rand() % MAX_FORTUNES;
    }

    printf("\nFortune Summary:\n");
    for (int i = 0; i < customerCount; i++) {
        printFortune(customers[i].name, fortunes[customers[i].fortuneIndex]);
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    tellFortunes();

    printf("\nThank you for using the Automated Fortune Teller. Have a great day!\n");
    return 0;
}