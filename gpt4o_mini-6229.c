//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
} Item;

typedef struct {
    char *name;
    char *description;
} Character;

void display_instructions() {
    printf("Welcome to 'Whispers in the Wind'!\n");
    printf("You will wander through a surreal landscape.\n");
    printf("Collect items, interact with characters, and escape this labyrinth.\n");
    printf("Type 'quit' to exit at any time.\n");
    printf("-------------------------------------------------\n");
}

void generate_random_item(Item *item) {
    const char *names[MAX_ITEMS] = {
        "Shattered Mirror",
        "Eternal Feather",
        "Dreamcatcher of Shadows",
        "Clock with No Hands",
        "Invisible Paintbrush",
        "Whispering Stone",
        "Rainbow Fog",
        "Fanged Butterfly",
        "Glass Heart",
        "Crown of Thorns"
    };

    const char *descriptions[MAX_ITEMS] = {
        "Reflects the fractured truths of reality.",
        "Carries the memories of forgotten dreams.",
        "Catches nightmares and turns them into whispers.",
        "Tells time in paradoxes.",
        "Colors what cannot be seen.",
        "Speaks the secrets of the earth.",
        "Hides stories within its vapor.",
        "Bites when you least expect it.",
        "Emits warmth despite its fragility.",
        "Reminds you of your struggles."
    };

    int index = rand() % MAX_ITEMS;
    strcpy(item->name, names[index]);
    strcpy(item->description, descriptions[index]);
}

void interact_with_character(Character *character) {
    printf("You approach %s. %s\n", character->name, character->description);
    printf("What would you like to say?\n");
    char input[100];
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove trailing newline
    printf("%s laughs softly at your words, but their eyes reveal a hidden truth.\n", character->name);
}

void play_game() {
    srand(time(NULL));
    display_instructions();

    Item items[MAX_ITEMS];
    Character characters[] = {
        {"The Man in the Moon", "A sorrowful figure who watches with luminous eyes."},
        {"The Singing Tree", "Its branches sway to unheard melodies."},
        {"The Wandering Cloud", "Forever searching for a home."},
    };

    int collected_items = 0;

    while (1) {
        printf("\nWhat would you like to do? (Type 'explore', 'inventory', or 'quit'):\n");
        char command[10];
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove trailing newline

        if (strcmp(command, "quit") == 0) {
            printf("You vanish into the whispering echoes of this realm.\n");
            break;
        }
        else if (strcmp(command, "explore") == 0) {
            if (collected_items < MAX_ITEMS) {
                Item new_item;
                generate_random_item(&new_item);
                printf("You discover a %s. %s\n", new_item.name, new_item.description);
                items[collected_items++] = new_item;
            } else {
                printf("You are surrounded by the remnants of your adventure. No more items to gather.\n");
            }

            if (rand() % 3 == 0) {
                int character_index = rand() % (sizeof(characters) / sizeof(Character));
                interact_with_character(&characters[character_index]);
            }
        }
        else if (strcmp(command, "inventory") == 0) {
            if (collected_items == 0) {
                printf("Your inventory is empty. Nothing but echoes of absence.\n");
            } else {
                printf("You possess:\n");
                for (int i = 0; i < collected_items; i++) {
                    printf("- %s: %s\n", items[i].name, items[i].description);
                }
            }
        } else {
            printf("Unfamiliar commands echo in the void. Try 'explore', 'inventory', or 'quit'.\n");
        }
    }
}

int main() {
    play_game();
    return 0;
}