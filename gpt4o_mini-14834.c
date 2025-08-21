//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 10

typedef struct {
    char name[20];
    int power;
} Artifact;

typedef struct {
    char name[20];
    int health;
    Artifact inventory[MAX_INVENTORY];
    int inventory_count;
} Hero;

typedef struct {
    char name[20];
    int health;
    int damage;
} Enemy;

Hero createHero(char *name) {
    Hero hero;
    strcpy(hero.name, name);
    hero.health = 100;
    hero.inventory_count = 0;
    return hero;
}

void addArtifact(Hero *hero, Artifact artifact) {
    if (hero->inventory_count < MAX_INVENTORY) {
        hero->inventory[hero->inventory_count++] = artifact;
        printf("%s has collected the artifact: %s\n", hero->name, artifact.name);
    } else {
        printf("The inventory of %s is full!\n", hero->name);
    }
}

void encounterEnemy(Hero *hero, Enemy enemy) {
    printf("A wild enemy, %s, appears!\n", enemy.name);
    while (hero->health > 0 && enemy.health > 0) {
        int attackPower = rand() % 20 + 10; // Hero attack power
        enemy.health -= attackPower;
        printf("%s attacks %s for %d damage!\n", hero->name, enemy.name, attackPower);
        
        if (enemy.health > 0) {
            hero->health -= enemy.damage;
            printf("%s attacks back for %d damage!\n", enemy.name, enemy.damage);
        }
        
        printf("%s's health: %d, %s's health: %d\n\n", hero->name, hero->health, enemy.name, enemy.health);
    }
    
    if (hero->health <= 0) {
        printf("%s has been defeated!\n", hero->name);
    } else {
        printf("%s has defeated %s!\n", hero->name, enemy.name);
    }
}

void showInventory(Hero hero) {
    if (hero.inventory_count == 0) {
        printf("%s's inventory is empty.\n", hero.name);
    } else {
        printf("%s's Inventory:\n", hero.name);
        for (int i = 0; i < hero.inventory_count; i++) {
            printf("  %d: %s (Power: %d)\n", i + 1, hero.inventory[i].name, hero.inventory[i].power);
        }
    }
}

int main() {
    srand(time(NULL));
    
    Hero hero = createHero("Sir Lancelot");
    
    Artifact artifact1 = {"Sword of Valor", 30};
    Artifact artifact2 = {"Shield of Wisdom", 20};
    addArtifact(&hero, artifact1);
    addArtifact(&hero, artifact2);
    
    Enemy enemy1 = {"Rogue Knight", 70, 15};
    Enemy enemy2 = {"Cursed Sorcerer", 80, 10};
    
    encounterEnemy(&hero, enemy1);
    showInventory(hero);
    
    if (hero.health > 0) {
        encounterEnemy(&hero, enemy2);
        showInventory(hero);
    }
    
    printf("The adventure of %s is complete!\n", hero.name);
    
    return 0;
}