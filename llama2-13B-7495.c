//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define some constants and variables
#define MAX_NAME_LENGTH 20
#define MAX_GREETING_LENGTH 50
#define MAX_NUMBER_OF_FRIENDS 10

// Structure to store information about a friend
typedef struct {
    char name[MAX_NAME_LENGTH];
    char greeting[MAX_GREETING_LENGTH];
} friend_t;

// Array to store information about friends
friend_t friends[MAX_NUMBER_OF_FRIENDS];

// Function to print a friendly greeting
void greet(void) {
    printf("Hello, my dear friend! 😊\n");
}

// Function to add a new friend
void add_friend(char *name, char *greeting) {
    int i;
    for (i = 0; i < MAX_NUMBER_OF_FRIENDS; i++) {
        if (strcmp(friends[i].name, name) != 0) {
            break;
        }
    }
    if (i == MAX_NUMBER_OF_FRIENDS) {
        printf("Sorry, I can't add any more friends! 😔\n");
        return;
    }
    strcpy(friends[i].name, name);
    strcpy(friends[i].greeting, greeting);
    printf("New friend added! 🎉\n");
}

// Function to print all friends and their greetings
void print_friends(void) {
    int i;
    for (i = 0; i < MAX_NUMBER_OF_FRIENDS; i++) {
        printf("%d. %s says %s 😊\n", i + 1, friends[i].name, friends[i].greeting);
    }
}

int main(void) {
    srand(time(NULL));  // For a randomized experience 😄

    // Add some friends
    add_friend("Alice", "Hi there!");
    add_friend("Bob", "What's up!");
    add_friend("Charlie", "Hello, my dear!");

    // Print all friends and their greetings
    print_friends();

    // Say hello to all friends
    for (int i = 0; i < MAX_NUMBER_OF_FRIENDS; i++) {
        greet();
    }

    return 0;
}