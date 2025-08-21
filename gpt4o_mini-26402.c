//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EPOCHS 5
#define MAX_TRAVELS 100

typedef struct {
    char name[50];
    char description[200];
    int year;
} Epoch;

typedef struct {
    Epoch epochs[MAX_EPOCHS];
    int travel_count;
} TimeMachine;

void init_epochs(Epoch *epochs) {
    strcpy(epochs[0].name, "The Dawn of Time");
    strcpy(epochs[0].description, "Witness the formation of the universe.");
    epochs[0].year = -1370000000; // Approximate age in years

    strcpy(epochs[1].name, "The Age of Dinosaurs");
    strcpy(epochs[1].description, "Roam the land with the mighty dinosaurs.");
    epochs[1].year = -230000000; // Approximate age in years

    strcpy(epochs[2].name, "The Renaissance");
    strcpy(epochs[2].description, "Experience the rebirth of art and culture.");
    epochs[2].year = 1400; // Approximate year

    strcpy(epochs[3].name, "The Industrial Revolution");
    strcpy(epochs[3].description, "Become part of the technological explosion.");
    epochs[3].year = 1760; // Approximate year

    strcpy(epochs[4].name, "The Future of Space Exploration");
    strcpy(epochs[4].description, "Discover what lies beyond the stars.");
    epochs[4].year = 2500; // Approximate year
}

void initialize_time_machine(TimeMachine *tm) {
    init_epochs(tm->epochs);
    tm->travel_count = 0;
    printf("Welcome to the Time Travel Simulator! Buckle up!\n");
}

void display_epochs(Epoch *epochs, int size) {
    printf("\nAvailable Epochs to Time Travel:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s (%d): %s\n", i, epochs[i].name, epochs[i].year, epochs[i].description);
    }
}

void travel_to_epoch(TimeMachine *tm, int index) {
    if (index < 0 || index >= MAX_EPOCHS) {
        printf("Oops! That's not a valid epoch!\n");
        return;
    }

    if (tm->travel_count >= MAX_TRAVELS) {
        printf("Oh no! You've reached the maximum number of travels!\n");
        return;
    }

    printf("Time traveling to: %s, Year: %d...\n", tm->epochs[index].name, tm->epochs[index].year);
    printf("Enjoy your visit! Remember to come back!\n");
    tm->travel_count++;
}

void display_travel_history(TimeMachine *tm) {
    printf("\nTotal travels made: %d\n", tm->travel_count);
    if (tm->travel_count == 0) {
        printf("No travels recorded yet!\n");
    } else {
        printf("You have explored the following epochs:\n");
        for (int i = 0; i < tm->travel_count; i++) {
            printf("%d. %s (Year: %d)\n", i + 1, tm->epochs[i].name, tm->epochs[i].year);
        }
    }
}

int main() {
    TimeMachine tm;
    initialize_time_machine(&tm);

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Display Available Epochs\n");
        printf("2. Time Travel\n");
        printf("3. Display Travel History\n");
        printf("4. Exit Simulator\n");

        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_epochs(tm.epochs, MAX_EPOCHS);
                break;
            case 2: {
                int travel_choice;
                display_epochs(tm.epochs, MAX_EPOCHS);
                printf("Select epoch to travel to (0-%d): ", MAX_EPOCHS - 1);
                scanf("%d", &travel_choice);
                travel_to_epoch(&tm, travel_choice);
                break;
            }
            case 3:
                display_travel_history(&tm);
                break;
            case 4:
                printf("Thank you for using the Time Travel Simulator! Safe travels!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}