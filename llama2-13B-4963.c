//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 1000

struct phonebook {
    char name[50];
    char number[20];
};

int main() {
    int i, j, k;
    struct phonebook pb[N];

    // Generate random phonebook entries
    for (i = 0; i < N; i++) {
        srand(time(NULL));
        strcpy(pb[i].name, "Random Name ");
        sprintf(pb[i].number, "%d", rand() % 100);
    }

    // Create a mystical phonebook menu
    for (i = 0; i < N; i++) {
        printf("%d: %s\n", i, pb[i].name);
        if (strcmp(pb[i].name, "Random Name ") == 0) {
            printf("You have dialed a mysterious number...\n");
            sprintf(pb[i].number, "This is the number of the universe! %d", i);
        }
    }

    // Calculate the average phonebook entry
    int sum = 0;
    for (i = 0; i < N; i++) {
        sum += atoi(pb[i].number);
    }
    printf("The average phone number is: %d\n", sum / N);

    // Generate a random phonebook entry and display it
    int random_entry = rand() % N;
    printf("A mysterious caller is trying to reach you...\n");
    printf("Their name is: %s\n", pb[random_entry].name);
    printf("Their number is: %s\n", pb[random_entry].number);

    // Allow the user to dial a number
    char user_input;
    printf("Enter a number to dial: ");
    scanf("%c", &user_input);

    // Check if the user entered a valid number
    for (i = 0; i < N; i++) {
        if (strcmp(user_input, pb[i].number) == 0) {
            printf("You have dialed %s\n", pb[i].name);
            break;
        }
    }

    // If the user entered an invalid number, display an error message
    if (i == N) {
        printf("Invalid number. Please try again.\n");
    }

    return 0;
}