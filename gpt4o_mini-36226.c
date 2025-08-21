//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int age;
    char occupation[NAME_LENGTH];
} User;

// Function prototypes
void generateUsers(User users[], int count);
void printUser(const User* user);
void printUsers(const User users[], int count);
void findUsersByAge(const User users[], int count, int age);
float calculateAverageAge(const User users[], int count);

int main() {
    User users[MAX_USERS];
    int userCount = 10;

    printf("~ Welcome to the Creative Data Mining Program ~\n");

    // Generate users
    generateUsers(users, userCount);
    printf("\nGenerated Random User Data:\n");
    printUsers(users, userCount);

    // Find users by a certain age
    int searchAge = 25;
    printf("\nSearching for users aged %d:\n", searchAge);
    findUsersByAge(users, userCount, searchAge);

    // Calculate average age
    float avgAge = calculateAverageAge(users, userCount);
    printf("\nThe average age of the users is: %.2f\n", avgAge);

    printf("\n~ Thank you for using the Creative Data Mining Program ~\n");
    return 0;
}

void generateUsers(User users[], int count) {
    const char* occupations[] = {"Engineer", "Doctor", "Artist", "Teacher", "Chef"};
    srand((unsigned int)time(NULL));

    for (int i = 0; i < count; i++) {
        snprintf(users[i].name, NAME_LENGTH, "User%d", i + 1);
        users[i].age = rand() % 40 + 20; // Random age between 20 and 60
        strcpy(users[i].occupation, occupations[rand() % 5]);
    }
}

void printUser(const User* user) {
    printf("Name: %s, Age: %d, Occupation: %s\n", user->name, user->age, user->occupation);
}

void printUsers(const User users[], int count) {
    for (int i = 0; i < count; i++) {
        printUser(&users[i]);
    }
}

void findUsersByAge(const User users[], int count, int age) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (users[i].age == age) {
            printUser(&users[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No users found with age %d.\n", age);
    }
}

float calculateAverageAge(const User users[], int count) {
    int totalAge = 0;
    for (int i = 0; i < count; i++) {
        totalAge += users[i].age;
    }
    return (float)totalAge / count;
}