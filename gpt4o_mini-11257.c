//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRAVELS 5

typedef struct {
    char era[30];
    char fun_fact[256];
} TimePeriod;

void initialize_time_periods(TimePeriod *periods) {
    strcpy(periods[0].era, "The Jurassic Period");
    strcpy(periods[0].fun_fact, "Dinosaurs roamed the Earth, and the first birds appeared!");

    strcpy(periods[1].era, "The Middle Ages");
    strcpy(periods[1].fun_fact, "Knights, castles, and the Bubonic plague changed Europe forever!");

    strcpy(periods[2].era, "The Age of Exploration");
    strcpy(periods[2].fun_fact, "Explorers like Columbus and Magellan expanded the known world!");

    strcpy(periods[3].era, "The Industrial Revolution");
    strcpy(periods[3].fun_fact, "Steam engines and factories transformed society and economy!");

    strcpy(periods[4].era, "The Digital Age");
    strcpy(periods[4].fun_fact, "Computers, the internet, and smartphones have changed how we live!");
}

void display_time_periods(TimePeriod *periods) {
    printf("Welcome to the Time Travel Simulator!\n");
    printf("Please choose a time period to travel to:\n");
    for (int i = 0; i < MAX_TRAVELS; i++) {
        printf("%d. %s\n", i + 1, periods[i].era);
    }
    printf("Enter the number of your choice (1 - %d): ", MAX_TRAVELS);
}

int main() {
    TimePeriod periods[MAX_TRAVELS];
    initialize_time_periods(periods);

    int choice = 0;

    while (1) {
        display_time_periods(periods);
        scanf("%d", &choice);

        if (choice < 1 || choice > MAX_TRAVELS) {
            printf("Oops! Invalid choice. Please try again.\n");
            continue;
        }

        printf("\n*** Woosh! ***\n");
        printf("You have traveled to %s!\n", periods[choice - 1].era);
        printf("Fun Fact: %s\n\n", periods[choice - 1].fun_fact);
        
        char continue_choice;
        printf("Do you want to travel to another time period? (y/n): ");
        scanf(" %c", &continue_choice);
        
        if (continue_choice != 'y' && continue_choice != 'Y') {
            printf("Thanks for using the Time Travel Simulator! Safe travels!\n");
            break;
        }
    }

    return 0;
}