//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int player_health = 100;
    int enemy_health = 50;

    printf("Welcome to the Space Adventure!\n");
    printf("You are a space explorer on a mission to defeat the evil alien.\n");
    printf("The alien has %d health points.\n", enemy_health);

    int choice;
    while(1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Attack\n");
        printf("2. Defend\n");
        printf("3. Heal\n");
        printf("4. Check health\n");
        printf("5. Quit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                if(player_health <= 0) {
                    printf("You are too weak to attack.\n");
                } else if(enemy_health <= 0) {
                    printf("You have defeated the alien!\n");
                    break;
                } else {
                    int damage = rand() % 10 + 1;
                    enemy_health -= damage;
                    printf("You attacked the alien and dealt %d damage.\n", damage);
                    if(enemy_health <= 0) {
                        printf("You have defeated the alien!\n");
                        break;
                    }
                }
                break;
            case 2:
                int defense = rand() % 10 + 1;
                player_health += defense;
                printf("You defended yourself and gained %d health points.\n", defense);
                break;
            case 3:
                int heal_amount = rand() % 10 + 1;
                player_health += heal_amount;
                if(player_health > 100) {
                    player_health = 100;
                }
                printf("You used a healing item and gained %d health points.\n", heal_amount);
                break;
            case 4:
                printf("Your current health is %d.\n", player_health);
                break;
            case 5:
                printf("Thanks for playing the Space Adventure!\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}