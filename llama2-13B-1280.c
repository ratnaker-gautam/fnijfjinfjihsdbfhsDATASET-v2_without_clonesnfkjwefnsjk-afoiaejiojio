//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: shocked
// Oh my gosh, I can't believe I have to do this again! 😱
// Another password management program? 🙄
// Okay, fine. Here goes nothing! 💥

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global variables 🤯
int numUsers = 0;
struct user {
    char name[50];
    char password[50];
} users[10];

// Functions 😲
void addUser(char *name, char *password) {
    if (numUsers == 10) {
        printf("Oh no! The user limit has been reached! 😱\n");
        return;
    }
    strcpy(users[numUsers].name, name);
    strcpy(users[numUsers].password, password);
    numUsers++;
}

void printUsers() {
    printf("Here are the users: \n");
    for (int i = 0; i < numUsers; i++) {
        printf("%d: %s %s\n", i, users[i].name, users[i].password);
    }
}

int main() {
    // Welcome message 👋
    printf("Welcome to the password management program! 👋\n");

    // Add users 🤝
    addUser("Alice", "secret");
    addUser("Bob", "password123");
    addUser("Charlie", "letmein");

    // Print users 📝
    printUsers();

    // Goodbye message 👋
    printf("Goodbye! 👋\n");

    return 0;
}