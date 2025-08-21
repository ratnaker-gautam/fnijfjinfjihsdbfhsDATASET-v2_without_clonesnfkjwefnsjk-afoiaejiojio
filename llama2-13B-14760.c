//LLAMA2-13B DATASET v1.0 Category: Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// Global variables
#define MAX_NAME_LENGTH 256
#define MAX_AGE 100
#define MAX_HEIGHT 200
#define MAX_WEIGHT 500

// Struct to store user information
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float height;
    float weight;
} user_info_t;

// Function to print a funny message
void print_funny_message(void) {
    printf("I'm not a doctor, but I can tell you that you're looking a little %s today! 😜\n",
           (get_random_adjective() == "fabulous") ? "fabulous" : "ridiculous");
}

// Function to get a random adjective
int get_random_adjective(void) {
    int adjective_index = rand() % 3;
    switch (adjective_index) {
        case 0:
            return "fabulous";
        case 1:
            return "ridiculous";
        case 2:
            return "amazing";
        default:
            return "random";
    }
}

// Function to print the user's information in a funny way
void print_user_info(user_info_t *user) {
    printf("Name: %s (%d years young and looking %s today)\n", user->name, user->age,
           (user->height > 180) ? "tall and proud" : "short and spry");
    printf("Height: %f meters (%f feet and %f inches)\n", user->height,
           (user->height > 180) ? "towering over everyone" : "barely reaching the counter");
    printf("Weight: %f kilograms (%f pounds and %f ounces)\n", user->weight,
           (user->weight > 50) ? "a heavyweight champion" : "a featherweight floater");
}

int main(void) {
    // Create a user object
    user_info_t user = {
        .name = "Bubblegum McSnuggles",
        .age = 27,
        .height = 175.3f,
        .weight = 52.1f
    };

    // Print the user's information in a funny way
    print_user_info(&user);

    // Print a funny message
    print_funny_message();

    // Get a random adjective and print it
    int adjective = get_random_adjective();
    printf("You're looking %s today, %s! 😜\n", adjective, user.name);

    // Wait for the user to press a key
    printf("Press a key to continue...\n");
    getchar();

    return 0;
}