//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_INVENTORY 10

typedef struct {
    char name[20];
    int wisdom;  // gives the player wisdom points
    int cursed;  // curse effect
} Book;

typedef struct {
    char name[20];
    Book books[MAX_INVENTORY];
    int bookCount;
} Room;

typedef struct {
    char name[20];
    int wisdomPoints;
    int cursedEffects;
} Player;

Room library[MAX_ROOMS];
Player player;

void initRooms() {
    strcpy(library[0].name, "Mystical Tomes");
    library[0].books[0] = (Book){"Philosopher's Stone", 20, 0};
    library[0].books[1] = (Book){"Cursed Grimoire", 0, 10};
    library[0].bookCount = 2;

    strcpy(library[1].name, "Ancient Scrolls");
    library[1].books[0] = (Book){"Scroll of Wisdom", 30, 0};
    library[1].books[1] = (Book){"Scroll of Doom", 0, 15};
    library[1].bookCount = 2;

    strcpy(library[2].name, "Lost Chronicles");
    library[2].books[0] = (Book){"Chronicle of Truth", 25, 0};
    library[2].books[1] = (Book){"Chronicles of Madness", 0, 20};
    library[2].bookCount = 2;

    strcpy(library[3].name, "Forgotten Narratives");
    library[3].books[0] = (Book){"Tale of Heroes", 40, 0};
    library[3].books[1] = (Book){"Tragedy of the Fallen", 0, 25};
    library[3].bookCount = 2;

    strcpy(library[4].name, "The Void");
    library[4].books[0] = (Book){"Book of Nothingness", 0, 50};
    library[4].bookCount = 1;  // Only one cursed book
}

void initPlayer() {
    strcpy(player.name, "Curious Explorer");
    player.wisdomPoints = 0;
    player.cursedEffects = 0;
}

void showStatus() {
    printf("\n=== Player Status ===\n");
    printf("Name: %s\n", player.name);
    printf("Wisdom Points: %d\n", player.wisdomPoints);
    printf("Cursed Effects: %d\n", player.cursedEffects);
}

void exploreRoom(int roomIndex) {
    Room room = library[roomIndex];
    printf("\nYou have entered: %s\n", room.name);
    printf("Books available:\n");
    
    for (int i = 0; i < room.bookCount; i++) {
        printf(" - %s (Wisdom: %d, Curse: %d)\n", room.books[i].name, room.books[i].wisdom, room.books[i].cursed);
    }

    printf("What will you do?\n");
    printf("1. Read a book\n");
    printf("2. Leave the room\n");

    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        int bookIndex;
        printf("Choose a book index (0 to %d): ", room.bookCount - 1);
        scanf("%d", &bookIndex);
        
        if (bookIndex >= 0 && bookIndex < room.bookCount) {
            Book selectedBook = room.books[bookIndex];
            player.wisdomPoints += selectedBook.wisdom;
            player.cursedEffects += selectedBook.cursed;
            printf("You read '%s'. Wisdom points gained: %d, Curse points gained: %d\n", selectedBook.name, selectedBook.wisdom, selectedBook.cursed);
        } else {
            printf("Invalid choice, leaving the room.\n");
        }
    } else if (choice == 2) {
        printf("You leave the room.\n");
    } else {
        printf("Invalid choice.\n");
    }
}

int main() {
    srand(time(NULL));
    initRooms();
    initPlayer();
    
    while (1) {
        showStatus();
        printf("\nChoose a room to explore (0 to %d, -1 to exit): ", MAX_ROOMS - 1);
        
        int roomChoice;
        scanf("%d", &roomChoice);
        
        if (roomChoice == -1) {
            printf("Exiting the mystical library. Farewell, explorer!\n");
            break;
        }
        
        if (roomChoice >= 0 && roomChoice < MAX_ROOMS) {
            exploreRoom(roomChoice);
        } else {
            printf("Invalid room choice, try again.\n");
        }
    }

    return 0;
}