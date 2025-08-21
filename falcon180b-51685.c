//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the function to print the current date and time
void print_date_and_time() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    printf("Current date and time: %s\n", asctime(t));
}

// Define the function to print a random number between 1 and 100
void print_random_number() {
    int rand_num = rand() % 100 + 1;
    printf("Random number between 1 and 100: %d\n", rand_num);
}

// Define the function to print the current weather
void print_weather() {
    printf("Current weather: sunny\n");
}

// Define the function to print a random quote
void print_quote() {
    char quotes[][100] = {
        "The best way to predict the future is to invent it. - Alan Kay",
        "Innovation distinguishes between a leader and a follower. - Steve Jobs",
        "I have not failed. I've just found 10,000 ways that won't work. - Thomas Edison"
    };

    int rand_index = rand() % 3;
    printf("Random quote: %s\n", quotes[rand_index]);
}

// Define the main function
int main() {
    int choice;

    // Print the menu
    printf("Select an option:\n");
    printf("1. Print current date and time\n");
    printf("2. Print a random number between 1 and 100\n");
    printf("3. Print the current weather\n");
    printf("4. Print a random quote\n");

    // Get the user's choice
    scanf("%d", &choice);

    // Perform the chosen action
    switch(choice) {
        case 1:
            print_date_and_time();
            break;
        case 2:
            print_random_number();
            break;
        case 3:
            print_weather();
            break;
        case 4:
            print_quote();
            break;
        default:
            printf("Invalid option.\n");
            break;
    }

    return 0;
}