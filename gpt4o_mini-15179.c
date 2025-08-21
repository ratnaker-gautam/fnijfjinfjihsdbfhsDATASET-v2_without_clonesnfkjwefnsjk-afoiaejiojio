//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void display_greeting() {
    printf("=====================================\n");
    printf("** Welcome to the Haunted House! **\n");
    printf("=====================================\n");
    printf("Can you escape the horrors within?\n");
}

void spooky_message() {
    const char *messages[] = {
        "You hear a whisper in the dark...",
        "A shadow moves quickly past you!",
        "Something cold brushes against your neck!",
        "The walls seem to be closing in!",
        "You find an old dusty picture of a ghost!",
        "The ground trembles beneath your feet!",
        "A door creaks open on its own!"
    };
    int index = rand() % (sizeof(messages) / sizeof(messages[0]));
    printf("%s\n", messages[index]);
}

void explore_room(int room_number) {
    printf("You are now in room %d...\n", room_number);
    spooky_message();
    
    char choice;
    printf("Do you want to (e)xit or (c)ontinue exploring? ");
    choice = getchar();
    getchar(); // to consume the newline character
    if (choice == 'e') {
        printf("You chose to escape the haunted house! Good luck!\n");
    } else if (choice == 'c') {
        if (room_number < 5) {
            explore_room(room_number + 1);
        } else {
            printf("You've found the exit! But wait...\n");
            spooky_message();
            printf("You escaped... for now.\n");
        }
    } else {
        printf("Invalid choice! The ghosts are closing in!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    display_greeting();
    explore_room(1);
    
    printf("=====================================\n");
    printf("** You have completed the adventure! **\n");
    printf("=====================================\n");
    
    return 0;
}