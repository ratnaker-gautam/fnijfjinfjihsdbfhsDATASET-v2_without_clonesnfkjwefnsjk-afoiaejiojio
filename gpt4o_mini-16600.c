//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define ROOM_DESC_LEN 256
#define MAX_NOTES 3
#define NOTE_LEN 128

typedef struct {
    char description[ROOM_DESC_LEN];
    char notes[MAX_NOTES][NOTE_LEN];
    int note_count;
} Room;

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].description, "You enter the dimly lit foyer, where shadows dance across the walls. A faint, sweet scent lingers in the air.");
    strcpy(rooms[0].notes[0], "In the corner of this room, a love letter whispers: 'My heart belongs to you, forever entwined with your very essence.'");
    strcpy(rooms[0].notes[1], "A ghostly message reads: 'Though separated by time, our love shall endure beyond the veil.'");
    rooms[0].note_count = 2;

    strcpy(rooms[1].description, "You step softly into a cozy parlor adorned with faded portraits. Their eyes seem to follow you...");
    strcpy(rooms[1].notes[0], "Scrawled on a dusty table: 'I would chase the stars for a glimpse of you, my dearest.'");
    rooms[1].note_count = 1;

    strcpy(rooms[2].description, "A moonlit hallway stretches before you, filled with echoing whispers of lost souls.");
    strcpy(rooms[2].notes[0], "A gentle tone emanates: 'Our hearts are woven together with threads of longing.'");
    strcpy(rooms[2].notes[1], "Carved in an ancient wall: 'Even in death, love's flame burns brightly.'");
    rooms[2].note_count = 2;

    strcpy(rooms[3].description, "You find yourself in a chilling library, where books rest like forgotten dreams.");
    strcpy(rooms[3].notes[0], "Between the pages of a novel lies a note: 'In this life or the next, I shall find you again.'");
    rooms[3].note_count = 1;

    strcpy(rooms[4].description, "At last, you arrive at the garden, bathed in moonlight with wildflowers swaying gently.");
    strcpy(rooms[4].notes[0], "A soft breeze carries a sigh: 'With every petal that falls, know that my love remains with you.'");
    rooms[4].note_count = 1;
}

void enter_room(const Room *room) {
    printf("\n%s\n", room->description);
    
    for (int i = 0; i < room->note_count; i++) {
        printf("Love Note: %s\n", room->notes[i]);
    }
}

int main() {
    Room hauntedHouse[MAX_ROOMS];
    srand(time(NULL));

    initialize_rooms(hauntedHouse);

    printf("Welcome to the Haunted House...\n");
    printf("As your heart races, you step through the creaking door...\n");

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("\nYou have entered Room %d:\n", i + 1);
        enter_room(&hauntedHouse[i]);

        if (i != MAX_ROOMS - 1) {
            printf("\nPress Enter to continue to the next room...");
            getchar(); // Wait for user input
        } else {
            printf("\nYou have explored all the rooms. The night is still young...\n");
            printf("The echoes of love linger on, like the moon's soft caress. Until next time...\n");
        }
    }

    return 0;
}