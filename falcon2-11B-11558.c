//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for the player
typedef struct {
    char name[100];
    int health;
    int experience;
} Player;

// Function to print the player's stats
void print_stats(Player *player) {
    printf("Name: %s\n", player->name);
    printf("Health: %d\n", player->health);
    printf("Experience: %d\n", player->experience);
}

// Function to read input from the user
void read_input(Player *player, char *input) {
    char c;
    while ((c = getchar())!= '\n') {
        *input++ = c;
    }
    *input = '\0';
}

// Function to process the user's input
void process_input(Player *player, char *input) {
    if (strcmp(input, "north") == 0) {
        printf("You walk north.\n");
        if (strcmp(input, "north") == 0) {
            printf("You find a chest.\n");
            printf("Do you want to open it? (y/n): ");
            read_input(player, input);
            if (strcmp(input, "y") == 0) {
                printf("You open the chest and find 500 gold.\n");
                player->experience += 50;
                printf("Do you want to continue? (y/n): ");
                read_input(player, input);
                if (strcmp(input, "y") == 0) {
                    printf("You continue walking north.\n");
                } else {
                    printf("You return to the starting point.\n");
                }
            } else {
                printf("You choose not to open the chest.\n");
                printf("Do you want to continue? (y/n): ");
                read_input(player, input);
                if (strcmp(input, "y") == 0) {
                    printf("You continue walking north.\n");
                } else {
                    printf("You return to the starting point.\n");
                }
            }
        } else {
            printf("You can't go north from here.\n");
            printf("Do you want to continue? (y/n): ");
            read_input(player, input);
            if (strcmp(input, "y") == 0) {
                printf("You continue walking north.\n");
            } else {
                printf("You return to the starting point.\n");
            }
        }
    } else if (strcmp(input, "east") == 0) {
        printf("You walk east.\n");
        if (strcmp(input, "east") == 0) {
            printf("You find a chest.\n");
            printf("Do you want to open it? (y/n): ");
            read_input(player, input);
            if (strcmp(input, "y") == 0) {
                printf("You open the chest and find 500 gold.\n");
                player->experience += 50;
                printf("Do you want to continue? (y/n): ");
                read_input(player, input);
                if (strcmp(input, "y") == 0) {
                    printf("You continue walking east.\n");
                } else {
                    printf("You return to the starting point.\n");
                }
            } else {
                printf("You choose not to open the chest.\n");
                printf("Do you want to continue? (y/n): ");
                read_input(player, input);
                if (strcmp(input, "y") == 0) {
                    printf("You continue walking east.\n");
                } else {
                    printf("You return to the starting point.\n");
                }
            }
        } else {
            printf("You can't go east from here.\n");
            printf("Do you want to continue? (y/n): ");
            read_input(player, input);
            if (strcmp(input, "y") == 0) {
                printf("You continue walking east.\n");
            } else {
                printf("You return to the starting point.\n");
            }
        }
    } else if (strcmp(input, "south") == 0) {
        printf("You walk south.\n");
        if (strcmp(input, "south") == 0) {
            printf("You find a chest.\n");
            printf("Do you want to open it? (y/n): ");
            read_input(player, input);
            if (strcmp(input, "y") == 0) {
                printf("You open the chest and find 500 gold.\n");
                player->experience += 50;
                printf("Do you want to continue? (y/n): ");
                read_input(player, input);
                if (strcmp(input, "y") == 0) {
                    printf("You continue walking south.\n");
                } else {
                    printf("You return to the starting point.\n");
                }
            } else {
                printf("You choose not to open the chest.\n");
                printf("Do you want to continue? (y/n): ");
                read_input(player, input);
                if (strcmp(input, "y") == 0) {
                    printf("You continue walking south.\n");
                } else {
                    printf("You return to the starting point.\n");
                }
            }
        } else {
            printf("You can't go south from here.\n");
            printf("Do you want to continue? (y/n): ");
            read_input(player, input);
            if (strcmp(input, "y") == 0) {
                printf("You continue walking south.\n");
            } else {
                printf("You return to the starting point.\n");
            }
        }
    } else if (strcmp(input, "west") == 0) {
        printf("You walk west.\n");
        if (strcmp(input, "west") == 0) {
            printf("You find a chest.\n");
            printf("Do you want to open it? (y/n): ");
            read_input(player, input);
            if (strcmp(input, "y") == 0) {
                printf("You open the chest and find 500 gold.\n");
                player->experience += 50;
                printf("Do you want to continue? (y/n): ");
                read_input(player, input);
                if (strcmp(input, "y") == 0) {
                    printf("You continue walking west.\n");
                } else {
                    printf("You return to the starting point.\n");
                }
            } else {
                printf("You choose not to open the chest.\n");
                printf("Do you want to continue? (y/n): ");
                read_input(player, input);
                if (strcmp(input, "y") == 0) {
                    printf("You continue walking west.\n");
                } else {
                    printf("You return to the starting point.\n");
                }
            }
        } else {
            printf("You can't go west from here.\n");
            printf("Do you want to continue? (y/n): ");
            read_input(player, input);
            if (strcmp(input, "y") == 0) {
                printf("You continue walking west.\n");
            } else {
                printf("You return to the starting point.\n");
            }
        }
    } else {
        printf("Invalid input.\n");
        printf("Do you want to continue? (y/n): ");
        read_input(player, input);
        if (strcmp(input, "y") == 0) {
            printf("You continue walking.\n");
        } else {
            printf("You return to the starting point.\n");
        }
    }
}

// Function to check if the player is dead
int is_dead(Player *player) {
    return (player->health <= 0);
}

// Function to end the game
void end_game(Player *player) {
    if (is_dead(player)) {
        printf("You have died.\n");
    } else {
        printf("You have won!\n");
    }
}

// Main function
int main() {
    Player player;
    char input[100];

    printf("Welcome to the text-based adventure game!\n");
    printf("Your name is %s and you are a brave adventurer.\n", player.name);
    printf("You have %d health and %d experience.\n", player.health, player.experience);

    while (1) {
        printf("What do you want to do? (north/east/south/west): ");
        read_input(&player, input);
        process_input(&player, input);
    }

    return 0;
}