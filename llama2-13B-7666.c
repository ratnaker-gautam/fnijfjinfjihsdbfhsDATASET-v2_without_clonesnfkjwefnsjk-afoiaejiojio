//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_DAMAGE 50

struct knight {
    int health;
    int damage;
};

void init_knight(struct knight *knight) {
    knight->health = MAX_HEALTH;
    knight->damage = MAX_DAMAGE;
}

void take_damage(struct knight *knight, int damage) {
    knight->health -= damage;
    if (knight->health <= 0) {
        printf("Thou hast succumbed to thy injuries and hast fallen in battle.\n");
        exit(1);
    }
}

void attack(struct knight *knight) {
    int roll = rand() % 20 + 1;
    if (roll > knight->damage) {
        printf("Thy blow striketh true and dealest %d points of damage!\n", roll);
        take_damage(knight, roll);
    } else {
        printf("Thy blow misseth thy mark and thou dost suffer a glancing blow, taking only %d points of damage.\n", roll);
        take_damage(knight, roll);
    }
}

void move(struct knight *knight, char direction) {
    switch (direction) {
        case 'n':
            knight->health += 5;
            break;
        case 's':
            knight->health -= 5;
            break;
        case 'e':
            knight->damage += 10;
            break;
        case 'w':
            knight->damage -= 10;
            break;
        default:
            printf("Invalid direction! Aborting program...\n");
            exit(1);
    }
}

int main() {
    struct knight knight;
    init_knight(&knight);

    while (1) {
        printf("Thou art a brave knight in a land of dragons and castles. What dost thou do?\n");
        char direction = getchar();
        move(&knight, direction);
        attack(&knight);
    }

    return 0;
}