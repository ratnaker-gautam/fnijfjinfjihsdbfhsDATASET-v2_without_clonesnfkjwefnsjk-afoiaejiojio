//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNE 50
#define MAX_LENGTH 80

typedef struct {
    char text[MAX_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNE] = {
    {"You will meet someone special today. ", 37},
    {"A financial opportunity is coming your way. ", 41},
    {"Good luck will follow you wherever you go. ", 38},
    {"You will receive unexpected news soon. ", 36},
    {"A friend in need is a friend indeed. ", 28},
    {"Your hard work will pay off in the end. ", 39},
    {"Success is just around the corner. ", 31},
    {"Love is in the air. ", 21},
    {"Don't worry, be happy! ", 24},
    {"You have a bright future ahead of you. ", 40}
};

void print_fortune(Fortune f) {
    printf("%s\n", f.text);
}

int main() {
    srand(time(NULL));
    int choice;

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");
        for (int i = 0; i < MAX_FORTUNE; i++) {
            printf("%d. %s\n", i + 1, fortunes[i].text);
        }
        printf("0. Exit\n");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= MAX_FORTUNE) {
            print_fortune(fortunes[choice - 1]);
        } else if (choice == 0) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}