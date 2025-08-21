//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ANSWERS 5

typedef struct {
    char name[20];
    int age;
    char occupation[20];
    int lucky_number;
} Person;

int main() {
    time_t t = time(NULL);
    srand(t);

    // Create an array of people
    Person people[MAX_ANSWERS] = {
        {"John Doe", 25, "Software Engineer", 13},
        {"Jane Doe", 30, "Teacher", 4},
        {"Peter Pan", 12, "Student", 8},
        {"Mary Poppins", 22, "Superhero", 11},
        {"Captain Hook", 40, "Pirate", 15}
    };

    // Get a random person
    int index = rand() % MAX_ANSWERS;

    // Print the person's fortune
    printf("Your fortune is: ");

    switch (index) {
        case 0:
            printf("You will have a bright future, filled with success and happiness.\n");
            break;
        case 1:
            printf("You will find love and prosperity, but be wary of challenges.\n");
            break;
        case 2:
            printf("You will experience great wealth and fame, but also challenges and adversity.\n");
            break;
        case 3:
            printf("You will have a strong mind and a bright future, but be cautious of your emotions.\n");
            break;
        case 4:
            printf("You will have a fulfilling life, filled with love, happiness, and success.\n");
            break;
    }

    // Print the person's lucky number
    printf("Your lucky number is: %d\n", people[index].lucky_number);

    return 0;
}