//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void start()
{
    printf("Welcome to the Adventure Game!\n");
    printf("What would you like to do?\n");
    printf("1. Start a new game\n");
    printf("2. Continue a saved game\n");
    printf("3. Quit\n");
    printf("Enter your choice: ");
    char choice[10];
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(choice); i++) {
        if (choice[i] == '1') {
            play();
            break;
        } else if (choice[i] == '2') {
            load();
            break;
        } else if (choice[i] == '3') {
            exit(0);
        }
    }
}

void play()
{
    printf("You are standing in a dark forest.\n");
    printf("There is a path leading north.\n");
    printf("What would you like to do?\n");
    printf("1. Go north\n");
    printf("2. Go south\n");
    printf("3. Go east\n");
    printf("4. Go west\n");
    printf("Enter your choice: ");
    char direction[10];
    fgets(direction, sizeof(direction), stdin);
    direction[strcspn(direction, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(direction); i++) {
        if (direction[i] == '1') {
            north();
            break;
        } else if (direction[i] == '2') {
            south();
            break;
        } else if (direction[i] == '3') {
            east();
            break;
        } else if (direction[i] == '4') {
            west();
            break;
        }
    }
}

void north()
{
    printf("You walk north into a clearing.\n");
    printf("There is a castle in the distance.\n");
    printf("What would you like to do?\n");
    printf("1. Go back\n");
    printf("2. Go to the castle\n");
    printf("Enter your choice: ");
    char direction[10];
    fgets(direction, sizeof(direction), stdin);
    direction[strcspn(direction, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(direction); i++) {
        if (direction[i] == '1') {
            north();
            break;
        } else if (direction[i] == '2') {
            castle();
            break;
        }
    }
}

void south()
{
    printf("You walk south back into the forest.\n");
    printf("What would you like to do?\n");
    printf("1. Go back\n");
    printf("2. Go east\n");
    printf("3. Go west\n");
    printf("Enter your choice: ");
    char direction[10];
    fgets(direction, sizeof(direction), stdin);
    direction[strcspn(direction, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(direction); i++) {
        if (direction[i] == '1') {
            south();
            break;
        } else if (direction[i] == '2') {
            east();
            break;
        } else if (direction[i] == '3') {
            west();
            break;
        }
    }
}

void east()
{
    printf("You walk east into a dense forest.\n");
    printf("What would you like to do?\n");
    printf("1. Go back\n");
    printf("2. Go north\n");
    printf("3. Go south\n");
    printf("Enter your choice: ");
    char direction[10];
    fgets(direction, sizeof(direction), stdin);
    direction[strcspn(direction, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(direction); i++) {
        if (direction[i] == '1') {
            east();
            break;
        } else if (direction[i] == '2') {
            north();
            break;
        } else if (direction[i] == '3') {
            south();
            break;
        }
    }
}

void west()
{
    printf("You walk west into a clearing.\n");
    printf("What would you like to do?\n");
    printf("1. Go back\n");
    printf("2. Go north\n");
    printf("3. Go south\n");
    printf("Enter your choice: ");
    char direction[10];
    fgets(direction, sizeof(direction), stdin);
    direction[strcspn(direction, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(direction); i++) {
        if (direction[i] == '1') {
            west();
            break;
        } else if (direction[i] == '2') {
            north();
            break;
        } else if (direction[i] == '3') {
            south();
            break;
        }
    }
}

void castle()
{
    printf("You approach the castle.\n");
    printf("What would you like to do?\n");
    printf("1. Go inside\n");
    printf("2. Go back\n");
    printf("Enter your choice: ");
    char direction[10];
    fgets(direction, sizeof(direction), stdin);
    direction[strcspn(direction, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(direction); i++) {
        if (direction[i] == '1') {
            castle();
            break;
        } else if (direction[i] == '2') {
            north();
            break;
        }
    }
}

void load()
{
    printf("What would you like to load?\n");
    printf("1. New game\n");
    printf("2. Saved game\n");
    printf("Enter your choice: ");
    char choice[10];
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(choice); i++) {
        if (choice[i] == '1') {
            printf("Starting new game...\n");
            start();
            break;
        } else if (choice[i] == '2') {
            printf("Loading saved game...\n");
            load();
            break;
        }
    }
}

void help()
{
    printf("Help:\n");
    printf("1. Start a new game\n");
    printf("2. Continue a saved game\n");
    printf("3. Quit\n");
    printf("Enter your choice: ");
    char choice[10];
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(choice); i++) {
        if (choice[i] == '1') {
            start();
            break;
        } else if (choice[i] == '2') {
            load();
            break;
        } else if (choice[i] == '3') {
            exit(0);
        }
    }
}

void status()
{
    printf("Status:\n");
    printf("You are standing in a dark forest.\n");
    printf("There is a path leading north.\n");
    printf("What would you like to do?\n");
    printf("1. Go north\n");
    printf("2. Go south\n");
    printf("3. Go east\n");
    printf("4. Go west\n");
    printf("Enter your choice: ");
    char direction[10];
    fgets(direction, sizeof(direction), stdin);
    direction[strcspn(direction, "\n")] = '\0';
    int i;
    for (i = 0; i < strlen(direction); i++) {
        if (direction[i] == '1') {
            north();
            break;
        } else if (direction[i] == '2') {
            south();
            break;
        } else if (direction[i] == '3') {
            east();
            break;
        } else if (direction[i] == '4') {
            west();
            break;
        }
    }
}

int main()
{
    while (1) {
        start();
    }
    return 0;
}