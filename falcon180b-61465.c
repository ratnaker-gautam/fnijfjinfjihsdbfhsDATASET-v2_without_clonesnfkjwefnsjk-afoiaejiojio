//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    { "You will have a pleasant surprise today. ", 37 },
    { "A new opportunity will come your way. ", 35 },
    { "Success is just around the corner. ", 33 },
    { "You will meet someone special soon. ", 31 },
    { "Your hard work will pay off. ", 29 },
    { "A friend will need your help. ", 27 },
    { "You will receive good news. ", 25 },
    { "A change is coming your way. ", 23 },
    { "You will overcome a challenge. ", 21 },
    { "A loved one will surprise you. ", 19 },
    { "You will have a lucky day. ", 17 },
    { "Your dreams will come true. ", 15 },
    { "You will find what you're looking for. ", 13 },
    { "You will make a new friend. ", 11 },
    { "You will have a successful trip. ", 9 },
    { "You will experience personal growth. ", 7 },
    { "You will achieve your goals. ", 5 },
    { "You will have a happy and fulfilling life. ", 3 },
    { "You will find true love. ", 1 }
};

void shuffleFortunes() {
    srand(time(NULL));
    for (int i = 0; i < MAX_FORTUNES; i++) {
        int j = rand() % MAX_FORTUNES;
        Fortune temp = fortunes[i];
        fortunes[i] = fortunes[j];
        fortunes[j] = temp;
    }
}

void printFortune(Fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    shuffleFortunes();
    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a number between 1 and %d:\n", MAX_FORTUNES);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= MAX_FORTUNES) {
            printFortune(fortunes[choice - 1]);
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 0);
    return 0;
}