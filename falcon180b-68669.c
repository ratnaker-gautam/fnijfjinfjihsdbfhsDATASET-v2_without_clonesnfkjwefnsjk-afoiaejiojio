//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int numFortunes = 0;

void addFortune(char* text) {
    if (numFortunes >= MAX_FORTUNES) {
        printf("Sorry, can't add any more fortunes.\n");
        return;
    }

    int length = strlen(text);
    if (length > MAX_FORTUNE_LENGTH) {
        printf("Sorry, fortune is too long.\n");
        return;
    }

    strcpy(fortunes[numFortunes].text, text);
    fortunes[numFortunes].length = length;
    numFortunes++;
}

void printFortune(int index) {
    if (index < 0 || index >= numFortunes) {
        printf("Sorry, no such fortune.\n");
        return;
    }

    printf("%s\n", fortunes[index].text);
}

int main() {
    srand(time(NULL));

    addFortune("You will have a peaceful day today.");
    addFortune("A pleasant surprise is waiting for you.");
    addFortune("You will find happiness in small things.");

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a fortune\n");
        printf("2. Add a fortune\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Your fortune is:\n");
                int fortuneIndex = rand() % numFortunes;
                printFortune(fortuneIndex);
                break;
            case 2:
                char text[MAX_FORTUNE_LENGTH];
                printf("Enter your fortune (max %d characters):\n", MAX_FORTUNE_LENGTH - 1);
                scanf("%[^\n]", text);
                addFortune(text);
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}