//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void start_game();
void play_level_one();
void play_level_two();
void play_level_three();
void play_level_four();
void print_instructions();
void delay(int seconds);

int main() {
    start_game();
    return 0;
}

void start_game() {
    printf("Welcome to the Surrealist Adventure!\n");
    printf("In this realm, logic is a suggestion and dreams are your guide.\n");
    print_instructions();
    play_level_one();
}

void print_instructions() {
    printf("\nInstructions:\n");
    printf("Type commands to interact with the game. Make choices wisely!\n");
    printf("Type 'exit' to leave the game at any time.\n\n");
}

void play_level_one() {
    char input[MAX_INPUT];
    printf("You find yourself in a garden where the flowers sing and the sky is a canvas. A mirror stands before you.\n");
    printf("What will you do? (look in the mirror / smell flowers / go further into the garden)\n");

    while (1) {
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "look in the mirror") == 0) {
            printf("The mirror reflects not your face, but a swirling vortex of colors.\n");
            play_level_two();
            break;
        } else if (strcmp(input, "smell flowers") == 0) {
            printf("The flowers emit a scent that transports you to memories long gone.\n");
            delay(2);
            printf("You are left pondering existence and the nature of time.\n");
        } else if (strcmp(input, "go further into the garden") == 0) {
            printf("You walk deeper into the garden, followed by a shadow that giggles.\n");
        } else if (strcmp(input, "exit") == 0) {
            printf("You leave this realm, but the memories linger...\n");
            exit(0);
        } else {
            printf("Unknown command. Try again.\n");
        }
    }
}

void play_level_two() {
    char input[MAX_INPUT];
    printf("\nYou plunge into the vortex, emerging in a room made entirely of books.\n");
    printf("Each book whispers secrets in forgotten languages. A wise owl stares at you.\n");
    printf("What will you do? (take a book / talk to the owl / leave the room)\n");

    while (1) {
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "take a book") == 0) {
            printf("You open a book, and a poem dances off the pages, wrapping around you like a gentle breeze.\n");
            play_level_three();
            break;
        } else if (strcmp(input, "talk to the owl") == 0) {
            printf("The owl hoots in riddles, offering you a path to wisdom or madness.\n");
            delay(2);
            printf("You understand neither and feel yourself unraveling.\n");
        } else if (strcmp(input, "leave the room") == 0) {
            printf("You exit through a door made of clouds, feeling lost yet at peace.\n");
            play_level_one();
            break;
        } else if (strcmp(input, "exit") == 0) {
            printf("You abandon this place of knowledge, your thoughts trailing behind you like shadows...\n");
            exit(0);
        } else {
            printf("Unknown command. Try again.\n");
        }
    }
}

void play_level_three() {
    char input[MAX_INPUT];
    printf("\nEmerging from the poem, you find yourself at the edge of a river of ink.\n");
    printf("A fish emerges, wearing spectacles and asking for a riddle.\n");
    printf("What will you do? (give a riddle / fish for wisdom / follow the river)\n");

    while (1) {
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "give a riddle") == 0) {
            printf("You speak a riddle, and the fish morphs into a wise old man!\n");
            printf("He grants you a choice: seek the land of dreams or wake from the dream.\n");
            play_level_four();
            break;
        } else if (strcmp(input, "fish for wisdom") == 0) {
            printf("You attempt to fish, but the fish swims away, laughing at your attempt.\n");
        } else if (strcmp(input, "follow the river") == 0) {
            printf("The river flows wildly, dragging you into a whirlpool of thoughts.\n");
        } else if (strcmp(input, "exit") == 0) {
            printf("You escape the river, but the ink stains your memories forever...\n");
            exit(0);
        } else {
            printf("Unknown command. Try again.\n");
        }
    }
}

void play_level_four() {
    char input[MAX_INPUT];
    printf("\nYou stand at a crossroads: the left path glimmers with promises, while the right hums with warnings.\n");
    printf("What will you do? (take left path / take right path / sit and think)\n");

    while (1) {
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "take left path") == 0) {
            printf("The left path fills you with light and joy, leading to endless wonders!\n");
            delay(2);
            printf("You have chosen the land of dreams.\n");
            printf("Congratulations, you have awakened a part of your soul!\n");
            exit(0);
        } else if (strcmp(input, "take right path") == 0) {
            printf("The right path whispers secrets of fear, but you feel stronger, braver...\n");
            delay(2);
            printf("Perhaps darkness is not your foe, but a teacher.\n");
            exit(0);
        } else if (strcmp(input, "sit and think") == 0) {
            printf("Sitting in silence, you understand both paths lead to self-discovery.\n");
        } else if (strcmp(input, "exit") == 0) {
            printf("You escape the crossroads, seeking clarity outside this realm...\n");
            exit(0);
        } else {
            printf("Unknown command. Try again.\n");
        }
    }
}

void delay(int seconds) {
    int milli_seconds = 1000 * seconds; // Convert to milliseconds
    clock_t start_time = clock();
    while (clock() < start_time + milli_seconds);
}