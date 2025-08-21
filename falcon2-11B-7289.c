//Falcon2-11B DATASET v1.0 Category: Memory management ; Style: post-apocalyptic
#include <stdio.h>

int main() {
    // Create a post-apocalyptic world
    int world = 100;
    
    // Create a hero
    int hero = 50;
    
    // Create a monster
    int monster = 75;
    
    // Create a weapon
    int weapon = 10;
    
    // Create a battle
    int battle = 1000;
    
    // Declare a variable for the outcome
    int outcome = 0;
    
    // Battle loop
    while (battle > 0) {
        // Hero attack
        if (hero > monster) {
            hero += weapon;
            monster -= weapon;
            outcome = 1;
        } else {
            hero -= weapon;
            monster += weapon;
            outcome = -1;
        }
        
        // Monster attack
        if (monster > hero) {
            hero -= weapon;
            monster += weapon;
            outcome = -1;
        } else {
            hero += weapon;
            monster -= weapon;
            outcome = 1;
        }
        
        // End of battle
        if (hero == 0 || monster == 0) {
            break;
        }
        
        // Decrease battle count
        battle--;
    }
    
    // Print the outcome
    if (outcome == 1) {
        printf("Hero wins!\n");
    } else if (outcome == -1) {
        printf("Monster wins!\n");
    } else {
        printf("Battle ends in a draw!\n");
    }
    
    return 0;
}