//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_USERS 100
#define MAX_MESSAGES 1000

// Structure to store user information
typedef struct {
    char name[50];
    int age;
    int messages_sent;
    int messages_received;
} user_t;

// Array to store user information
user_t users[MAX_USERS];

// Function to initialize user information
void init_users() {
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        users[i].name[0] = '\0';
        users[i].age = 0;
        users[i].messages_sent = 0;
        users[i].messages_received = 0;
    }
}

// Function to add a new user
void add_user(char *name, int age) {
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        if (strcmp(users[i].name, name) == 0) {
            // User already exists, update the age
            users[i].age = age;
            return;
        }
    }
    // User does not exist, add a new one
    strcpy(users[i].name, name);
    users[i].age = age;
    users[i].messages_sent = 0;
    users[i].messages_received = 0;
    i++;
}

// Function to send a message
void send_message(int user_id, char *message) {
    users[user_id].messages_sent++;
    // Add the message to a circular buffer
    char *buffer = (char *)malloc(50 * sizeof(char));
    int len = 0;
    int i;
    for (i = 0; i < 50; i++) {
        buffer[i] = message[i];
        len++;
    }
    buffer[50] = '\0';
    users[user_id].messages_received++;
}

// Function to print user information
void print_users() {
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        printf("%d - %s (%d years old, %d messages sent, %d messages received)\n",
               i, users[i].name, users[i].age, users[i].messages_sent, users[i].messages_received);
    }
}

int main() {
    srand(time(NULL));

    // Initialize user information
    init_users();

    // Add some users
    add_user("Alice", 25);
    add_user("Bob", 30);
    add_user("Charlie", 20);

    // Send some messages
    send_message(0, "Hello, world!");
    send_message(1, "How are you?");
    send_message(2, "I'm good, thanks!");

    // Print user information
    print_users();

    return 0;
}