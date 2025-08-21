//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random integer between 1 and 10
int getRandomInt() {
    return rand() % 11;
}

int main() {
    char ch;
    int level, room, x, y;
    srand(time(NULL));

    printf("Welcome to the C Rogue-like Game!\n\n");
    printf("You are in a dark dungeon. You can see nothing. What do you do?\n\n");
    printf("1. Move forward\n2. Move backward\n3. Move left\n4. Move right\n");
    scanf("%c", &ch);

    while (ch!= 'q') {
        level = 1;
        room = 1;

        printf("Level: %d\n", level);
        printf("Room: %d\n\n", room);

        printf("You are in a room with a door to the north.\n");
        printf("What do you do?\n\n");
        printf("1. Go north\n2. Go east\n3. Go west\n4. Go south\n");
        scanf("%c", &ch);

        switch (ch) {
            case '1':
                room = getRandomInt();
                break;
            case '2':
                room = getRandomInt();
                break;
            case '3':
                room = getRandomInt();
                break;
            case '4':
                room = getRandomInt();
                break;
            default:
                printf("Invalid input.\n\n");
                break;
        }

        printf("You are in a room with a door to the %c.\n", ch);

        if (room == 1) {
            printf("The door is locked. What do you do?\n\n");
            printf("1. Try to open the door\n2. Look for a key\n");
            scanf("%c", &ch);

            switch (ch) {
                case '1':
                    printf("You try to open the door, but it is locked.\n\n");
                    break;
                case '2':
                    printf("You look for a key and find one on the ground.\n");
                    printf("You open the door and enter the next room.\n\n");
                    room = 2;
                    break;
                default:
                    printf("Invalid input.\n\n");
                    break;
            }
        } else if (room == 2) {
            printf("You are in a room with a chest. What do you do?\n\n");
            printf("1. Open the chest\n2. Leave the room\n");
            scanf("%c", &ch);

            switch (ch) {
                case '1':
                    printf("You open the chest and find a treasure map.\n");
                    printf("You enter the next room.\n\n");
                    room = 3;
                    break;
                case '2':
                    printf("You leave the room and enter the next room.\n\n");
                    break;
                default:
                    printf("Invalid input.\n\n");
                    break;
            }
        } else if (room == 3) {
            printf("You are in a room with a trapdoor. What do you do?\n\n");
            printf("1. Open the trapdoor\n2. Leave the room\n");
            scanf("%c", &ch);

            switch (ch) {
                case '1':
                    printf("You open the trapdoor and find a secret passage.\n");
                    printf("You enter the next room.\n\n");
                    room = 4;
                    break;
                case '2':
                    printf("You leave the room and enter the next room.\n\n");
                    break;
                default:
                    printf("Invalid input.\n\n");
                    break;
            }
        } else if (room == 4) {
            printf("You are in a room with a dragon. What do you do?\n\n");
            printf("1. Fight the dragon\n2. Run away\n");
            scanf("%c", &ch);

            switch (ch) {
                case '1':
                    printf("You fight the dragon and win.\n\n");
                    printf("Congratulations! You have beaten the game.\n\n");
                    break;
                case '2':
                    printf("You run away from the dragon.\n");
                    printf("You enter the next room.\n\n");
                    break;
                default:
                    printf("Invalid input.\n\n");
                    break;
            }
        } else {
            printf("You are in a room with a dead end. What do you do?\n\n");
            printf("1. Turn around\n2. Go back\n");
            scanf("%c", &ch);

            switch (ch) {
                case '1':
                    printf("You turn around and enter the next room.\n\n");
                    break;
                case '2':
                    printf("You go back and enter the next room.\n\n");
                    break;
                default:
                    printf("Invalid input.\n\n");
                    break;
            }
        }
    }

    return 0;
}