//GPT-4o-mini DATASET v1.0 Category: Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20
#define MAX_STARS 100

struct Entity {
    char symbol;
    int x, y;
};

void draw_star(int x, int y) {
    if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
        printf("\033[%d;%dH*", y + 1, x + 1);
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

void print_message(const char *message) {
    clear_screen();
    printf("%s\n", message);
    fflush(stdout);
}

void generate_stars(struct Entity stars[], int count) {
    for (int i = 0; i < count; i++) {
        stars[i].symbol = '*';
        stars[i].x = rand() % SCREEN_WIDTH;
        stars[i].y = rand() % SCREEN_HEIGHT;
    }
}

void display_stars(struct Entity stars[], int count) {
    clear_screen();
    for (int i = 0; i < count; i++) {
        draw_star(stars[i].x, stars[i].y);
    }
    fflush(stdout);
}

void perform_strange_operations(struct Entity stars[], int count) {
    for (int i = 0; i < count; i++) {
        stars[i].x += (rand() % 3) - 1; // Move left, right, or stay
        stars[i].y += (rand() % 3) - 1; // Move up, down, or stay
        // Wrap around the screen
        if (stars[i].x < 0) stars[i].x = SCREEN_WIDTH - 1;
        if (stars[i].x >= SCREEN_WIDTH) stars[i].x = 0;
        if (stars[i].y < 0) stars[i].y = SCREEN_HEIGHT - 1;
        if (stars[i].y >= SCREEN_HEIGHT) stars[i].y = 0;
    }
}

void surreal_riddle(const char *input) {
    char response[100] = "The answer lies within the whispers of the night.";
    if (strstr(input, "stars") != NULL) {
        strcat(response, " Each star is a dream unfulfilled.");
    }
    if (strstr(input, "moon") != NULL) {
        strcat(response, " The moon steals shadows like a thief in the night.");
    }
    printf("\nRiddle response: %s\n", response);
}

int main() {
    srand(time(NULL));
    struct Entity stars[MAX_STARS];
    generate_stars(stars, MAX_STARS);

    char user_input[50];
    int running = 1;

    print_message("A surreal night awaits...");

    while (running) {
        display_stars(stars, MAX_STARS);
        perform_strange_operations(stars, MAX_STARS);

        printf("\nWhisper your secrets to the universe: ");
        fgets(user_input, sizeof(user_input), stdin);
        user_input[strcspn(user_input, "\n")] = 0; // Remove newline

        if (strcmp(user_input, "exit") == 0) {
            running = 0;
            print_message("You have escaped the stars, but they will follow you.");
        } else {
            surreal_riddle(user_input);
        }

        usleep(500000); // Help the surreal night to linger a bit
    }

    return 0;
}