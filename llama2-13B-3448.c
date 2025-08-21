//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_USERS 100
#define MAX_PASSWD 20
#define MAX_NAME 20

struct user {
    char name[MAX_NAME];
    char passwd[MAX_PASSWD];
    int age;
};

int main() {
    struct user users[MAX_USERS];
    int i;

    // Initialize users array with random data
    for (i = 0; i < MAX_USERS; i++) {
        users[i].name[0] = 'a' + (rand() % 26);
        users[i].passwd[0] = 'a' + (rand() % 26);
        users[i].age = (rand() % 100) + 1;
    }

    // Print out the users array
    for (i = 0; i < MAX_USERS; i++) {
        printf("%d. %s (%s, %d years old)\n", i + 1, users[i].name, users[i].passwd, users[i].age);
    }

    // Ask the user to input a name and password
    printf("Please enter your name and password: ");
    char name[MAX_NAME];
    char passwd[MAX_PASSWD];
    fgets(name, MAX_NAME, stdin);
    fgets(passwd, MAX_PASSWD, stdin);

    // Check if the input matches any user in the array
    int found = 0;
    for (i = 0; i < MAX_USERS; i++) {
        if (strcmp(users[i].name, name) == 0 && strcmp(users[i].passwd, passwd) == 0) {
            found = 1;
            break;
        }
    }

    // If the input does not match any user, print an error message
    if (found == 0) {
        printf("Invalid username or password. Try again.\n");
    }

    // If the input matches a user, print out their information
    else {
        printf("Welcome, %s (%s, %d years old).\n", name, passwd, users[i].age);
    }

    return 0;
}