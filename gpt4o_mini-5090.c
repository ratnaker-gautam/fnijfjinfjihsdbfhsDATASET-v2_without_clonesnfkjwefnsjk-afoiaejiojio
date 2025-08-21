//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void startGame();
void chooseMorningActivity();
void chooseAfternoonActivity();
void chooseEveningActivity();

int main() {
    startGame();
    return 0;
}

void startGame() {
    printf("Welcome to 'A Day in Life' Adventure!  \n");
    printf("You will make choices that affect your day. Are you ready to begin? (yes/no)  \n");

    char response[4];
    scanf("%3s", response);

    if (strcmp(response, "yes") == 0) {
        printf("Great! Let's start your day.  \n\n");
        chooseMorningActivity();
    } else {
        printf("Maybe next time! Goodbye!  \n");
    }
}

void chooseMorningActivity() {
    printf("It's morning, and you have some activities to choose from.  \n");
    printf("1. Go for a morning jog  \n");
    printf("2. Sleep for another hour  \n");
    printf("3. Make breakfast  \n");

    int choice;
    printf("Enter the number of your choice: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
        printf("You went for a jog and feel refreshed and full of energy!  \n");
        break;
    case 2:
        printf("You slept for another hour, feeling groggy but rested.  \n");
        break;
    case 3:
        printf("You made a delicious breakfast and feel ready for the day ahead!  \n");
        break;
    default:
        printf("Invalid choice! Please try again.  \n");
        chooseMorningActivity();
        return;
    }

    printf("\nNow, it's time for the afternoon!  \n");
    chooseAfternoonActivity();
}

void chooseAfternoonActivity() {
    printf("It's afternoon. What would you like to do?  \n");
    printf("1. Go to the gym  \n");
    printf("2. Read a book  \n");
    printf("3. Meet with friends  \n");

    int choice;
    printf("Enter the number of your choice: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
        printf("You had an intense workout at the gym. Your body feels great!  \n");
        break;
    case 2:
        printf("You lost yourself in the pages of a book. A good way to spend the afternoon!  \n");
        break;
    case 3:
        printf("You had a fantastic time meeting with friends. Laughter filled the air!  \n");
        break;
    default:
        printf("Invalid choice! Please try again.  \n");
        chooseAfternoonActivity();
        return;
    }

    printf("\nFinally, it's evening!  \n");
    chooseEveningActivity();
}

void chooseEveningActivity() {
    printf("It's evening. Choose how to spend your time!  \n");
    printf("1. Watch a movie  \n");
    printf("2. Go for a walk  \n");
    printf("3. Prepare for tomorrow  \n");

    int choice;
    printf("Enter the number of your choice: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
        printf("You watched an exciting movie and enjoyed the story!  \n");
        break;
    case 2:
        printf("You went for a peaceful walk under the stars. It was refreshing!  \n");
        break;
    case 3:
        printf("You prepared for tomorrow, ensuring a smooth start to the next day.  \n");
        break;
    default:
        printf("Invalid choice! Please try again.  \n");
        chooseEveningActivity();
        return;
    }

    printf("\nYour day has come to an end. Thank you for playing!  \n");
    printf("Would you like to play again? (yes/no)  \n");

    char response[4];
    scanf("%3s", response);
    if (strcmp(response, "yes") == 0) {
        startGame();
    } else {
        printf("Goodbye! Have a great day!  \n");
    }
}