//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_USERS 3
#define PLANET_NAME_LENGTH 20
#define CARGO_LIMIT 100

typedef struct {
    char name[PLANET_NAME_LENGTH];
    int resources; // Resource count for trading
} Planet;

typedef struct {
    char name[PLANET_NAME_LENGTH];
    int cargo; // Amount of cargo the user is carrying
    int balance; // User's currency
} User;

void initializePlanets(Planet planets[]) {
    const char *names[MAX_PLANETS] = {"Zyphor", "Kaleon", "Draykor", "Vorath", "Quelnis"};
    for (int i = 0; i < MAX_PLANETS; i++) {
        strncpy(planets[i].name, names[i], PLANET_NAME_LENGTH);
        planets[i].resources = rand() % 500 + 100; // Random resources between 100 and 600
    }
}

void initializeUsers(User users[]) {
    const char *userNames[MAX_USERS] = {"Captain A", "Commander B", "Pilot C"};
    for (int i = 0; i < MAX_USERS; i++) {
        strncpy(users[i].name, userNames[i], PLANET_NAME_LENGTH);
        users[i].cargo = 0;
        users[i].balance = 1000; // Start each user with 1000 currency
    }
}

void displayPlanets(Planet planets[]) {
    printf("=== Planets Overview ===\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet: %s | Resources: %d\n", planets[i].name, planets[i].resources);
    }
}

void displayUsers(User users[]) {
    printf("=== Users Overview ===\n");
    for (int i = 0; i < MAX_USERS; i++) {
        printf("User: %s | Cargo: %d | Balance: %d\n", users[i].name, users[i].cargo, users[i].balance);
    }
}

void tradeResources(User *user, Planet *planet) {
    int amount;
    printf("How much do you want to trade with %s? (Available: %d) ", planet->name, planet->resources);
    scanf("%d", &amount);

    if (amount <= planet->resources && amount + user->cargo <= CARGO_LIMIT) {
        user->cargo += amount;
        user->balance += amount * 10; // Each resource sells for 10 currency
        planet->resources -= amount;
        printf("Trade successful! You now have %d cargo and %d balance.\n", user->cargo, user->balance);
    } else {
        printf("Trade failed! Check your cargo limit or planet resources.\n");
    }
}

void travelToPlanet(User *user, Planet planets[]) {
    int choice;
    printf("Choose a planet to travel to (1 to %d): ", MAX_PLANETS);
    scanf("%d", &choice);
    if (choice < 1 || choice > MAX_PLANETS) {
        printf("Invalid choice! Returning to main menu.\n");
        return;
    }
    printf("Traveling to %s...\n", planets[choice-1].name);
    tradeResources(user, &planets[choice-1]);
}

void startAdventure(User users[], Planet planets[]) {
    int userChoice;
    printf("=== Space Adventure ===\n");
    while (1) {
        displayUsers(users);
        printf("Choose your user (1 to %d) or enter 0 to exit: ", MAX_USERS);
        scanf("%d", &userChoice);
        if (userChoice == 0) {
            printf("Ending adventure...\n");
            return;
        }
        if (userChoice < 1 || userChoice > MAX_USERS) {
            printf("Invalid choice! Try again.\n");
            continue;
        }
        
        User *currentUser = &users[userChoice - 1];
        travelToPlanet(currentUser, planets);
    }
}

int main() {
    srand(time(NULL)); // Seed for random numbers
    Planet planets[MAX_PLANETS];
    User users[MAX_USERS];

    initializePlanets(planets);
    initializeUsers(users);
   
    startAdventure(users, planets);
    
    return 0;
}