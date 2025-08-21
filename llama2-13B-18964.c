//LLAMA2-13B DATASET v1.0 Category: Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAGIC_NUMBER 42

// Declare a function to generate a random number between 1 and 10
int get_random_number() {
    return (rand() % 10) + 1;
}

// Declare a function to print a cheerful message
void print_cheerful_message() {
    printf("WOOHOO! It's a beautiful day in C land! 😊\n");
}

// Declare a function to print a happy face
void print_happy_face() {
    printf(":)");
}

int main() {
    // Declare a variable to store the user's name
    char user_name[MAX_LENGTH];

    // Ask the user for their name
    printf("What's your name? ");
    fgets(user_name, MAX_LENGTH, stdin);

    // Print a cheerful message with the user's name
    printf("HELLO, %s! 😊\n", user_name);

    // Generate a random number between 1 and 10
    int random_number = get_random_number();

    // Print the random number and a happy face
    printf("%d 😄\n", random_number);

    // Print another cheerful message with the user's name
    print_cheerful_message();

    // Ask the user for their favorite color
    printf("What's your favorite color? ");
    char favorite_color[MAX_LENGTH];
    fgets(favorite_color, MAX_LENGTH, stdin);

    // Print a happy face and the user's favorite color
    print_happy_face();
    printf("You love %s! 😊\n", favorite_color);

    // Print a final cheerful message
    print_cheerful_message();

    return 0;
}