//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    char name[20];
    int health;
    int attack;
} hero_t;

hero_t heroes[5] = {
    {"Braveheart", 100, 5},
    {"Little Lion", 50, 3},
    {"Wise Wizard", 75, 6},
    {"Fast Fox", 80, 4},
    {"Strong Swordsman", 90, 7}
};

void game_loop(void);
void draw_hero(hero_t *hero);
void handle_input(hero_t *hero);

int main(void) {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        heroes[i].health = rand() % 100;
    }

    game_loop();

    return 0;
}

void game_loop(void) {
    int input;

    while (1) {
        for (int i = 0; i < 5; i++) {
            draw_hero(&heroes[i]);
            printf("Current health: %d\n", heroes[i].health);
        }

        input = getchar();

        if (input == 'q') {
            break;
        }

        for (int i = 0; i < 5; i++) {
            handle_input(&heroes[i]);
        }
    }
}

void draw_hero(hero_t *hero) {
    int y = (WINDOW_HEIGHT - 20) / 2;
    int x = (WINDOW_WIDTH - 20) / 2;

    printf("   %-20s  %5d  %5d\n", hero->name, hero->health, hero->attack);

    for (int i = 0; i < 20; i++) {
        if (i < hero->health) {
            printf("   ");
        } else {
            printf("_ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _");
        }
    }

    for (int i = 0; i < 20; i++) {
        if (i < hero->attack) {
            printf("   ");
        } else {
            printf("_ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _");
        }
    }

    printf("\n");
}

void handle_input(hero_t *hero) {
    if (hero->health > 0) {
        int attack = rand() % 5 + 1;

        if (attack > hero->attack) {
            attack = hero->attack;
        }

        printf("You attacked for %d damage!\n", attack);

        hero->health -= attack;
    }
}