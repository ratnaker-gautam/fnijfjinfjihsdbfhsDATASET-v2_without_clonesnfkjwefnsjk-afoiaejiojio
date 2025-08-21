//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define MAX_CUSTOMERS 5

// Fortune Teller struct to store customer info and fortune
typedef struct {
    char name[50];
    char fortune[256];
} Customer;

void displayFortune(const Customer *customer) {
    printf("-----\n");
    printf("Fortune for %s:\n", customer->name);
    printf("%s\n", customer->fortune);
    printf("-----\n");
}

void randomizeFortunes(char fortunes[][256], int count) {
    srand(time(NULL));
    for(int i = 0; i < count; i++) {
        int j = rand() % count;
        char temp[256];
        strcpy(temp, fortunes[i]);
        strcpy(fortunes[i], fortunes[j]);
        strcpy(fortunes[j], temp);
    }
}

void createFortuneList(char fortunes[][256]) {
    sprintf(fortunes[0], "You will find a hidden talent within yourself.");
    sprintf(fortunes[1], "A journey of a thousand miles begins with a single step.");
    sprintf(fortunes[2], "You will meet someone special soon.");
    sprintf(fortunes[3], "Opportunities are coming your way, be ready!");
    sprintf(fortunes[4], "An unexpected event will bring you joy.");
    sprintf(fortunes[5], "You've got a friend in a high place.");
    sprintf(fortunes[6], "Your perseverance will pay off soon.");
    sprintf(fortunes[7], "Laughter is the best medicine; use it often.");
    sprintf(fortunes[8], "A surprise visit will ignite your spirit.");
    sprintf(fortunes[9], "Trust your instincts; they're leading you in the right direction.");
}

void getCustomerInfo(Customer *customer) {
    printf("Enter your name: ");
    fgets(customer->name, sizeof(customer->name), stdin);
    customer->name[strcspn(customer->name, "\n")] = '\0'; // Remove newline character
}

void assignFortune(Customer *customer, char fortunes[][256]) {
    int index = rand() % MAX_FORTUNES;
    strcpy(customer->fortune, fortunes[index]);
}

int main() {
    char fortunes[MAX_FORTUNES][256];
    Customer customers[MAX_CUSTOMERS];
    int customerCount = 0;

    createFortuneList(fortunes);

    // Randomize the fortune list for variety
    randomizeFortunes(fortunes, MAX_FORTUNES);

    printf("Welcome to the Fortune Teller Program!\n");
    
    while (customerCount < MAX_CUSTOMERS) {
        getCustomerInfo(&customers[customerCount]);
        assignFortune(&customers[customerCount], fortunes);
        displayFortune(&customers[customerCount]);
        
        customerCount++;
        char choice;
        if (customerCount < MAX_CUSTOMERS) {
            printf("Would another person like a fortune? (Y/N): ");
            scanf(" %c", &choice);
            getchar();  // Clear the newline from the buffer
            if (choice != 'Y' && choice != 'y') {
                break;
            }
        }
    }

    printf("Thank you for visiting the Fortune Teller!\n");
    return 0;
}