//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNE 100
#define MAX_LENGTH 80

struct {
    char text[MAX_LENGTH];
    int length;
} fortunes[MAX_FORTUNE] = {
    {"You will meet someone special today. ", 34},
    {"A pleasant surprise awaits you. ", 32},
    {"You will have good luck in the near future. ", 38},
    {"Your hard work will pay off soon. ", 35},
    {"You will receive an unexpected gift. ", 33},
    {"A new opportunity is coming your way. ", 37},
    {"You will find happiness in small things. ", 36},
    {"A friend will need your help today. ", 31},
    {"You will learn something new today. ", 30},
    {"You will have a productive day. ", 29}
};

void print_fortune(int index) {
    printf("%s\n", fortunes[index].text);
}

int main() {
    srand(time(NULL));
    int choice;

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Get a random fortune and print it
                int index = rand() % MAX_FORTUNE;
                print_fortune(index);
                break;
            case 2:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice!= 2);

    return 0;
}