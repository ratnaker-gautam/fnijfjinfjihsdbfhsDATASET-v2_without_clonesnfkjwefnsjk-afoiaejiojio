//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure of a spell
typedef struct {
    char name[50];
    char type[30];
    char effect[100];
} Spell;

// Function declarations
void loadSpells(Spell spells[], int *count);
void displaySpell(Spell spell);
void searchSpell(Spell spells[], int count, const char *name);
void printSpellIndex(Spell spells[], int count);

int main() {
    Spell spells[100];
    int count = 0;
    
    // A grand gathering of spells
    printf("=== Welcome to the Grand Spell Database ===\n");
    printf("Loading the arcane spells from the ancient tome...\n");

    loadSpells(spells, &count);
    
    printSpellIndex(spells, count);
    
    char spellName[50];
    
    printf("\nEnter the name of the spell to summon (or type 'exit' to leave): ");
    while (1) {
        scanf("%s", spellName);
        if (strcmp(spellName, "exit") == 0) {
            printf("Farewell, noble wizard!\n");
            break;
        }
        searchSpell(spells, count, spellName);
    }
    
    return 0;
}

void loadSpells(Spell spells[], int *count) {
    // An ancient spell tome with spells
    strcpy(spells[(*count)++].name, "Fireball");
    strcpy(spells[(*count) - 1].type, "Evocation");
    strcpy(spells[(*count) - 1].effect, "A bright streak flashes from your pointing finger to a point you choose within range.");

    strcpy(spells[(*count)++].name, "Healing Light");
    strcpy(spells[(*count) - 1].type, "Abjuration");
    strcpy(spells[(*count) - 1].effect, "You emit profound warmth and light, healing your allies.");

    strcpy(spells[(*count)++].name, "Invisibility");
    strcpy(spells[(*count) - 1].type, "Illusion");
    strcpy(spells[(*count) - 1].effect, "You become unseen for a short duration.");

    strcpy(spells[(*count)++].name, "Lightning Bolt");
    strcpy(spells[(*count) - 1].type, "Evocation");
    strcpy(spells[(*count) - 1].effect, "A stroke of lightning strikes and forces enemies to flee.");

    strcpy(spells[(*count)++].name, "Summon Familiar");
    strcpy(spells[(*count) - 1].type, "Conjuration");
    strcpy(spells[(*count) - 1].effect, "You call forth an animal servant to assist you in your adventures.");
}

void displaySpell(Spell spell) {
    printf("\nSpell Name: %s\n", spell.name);
    printf("Type: %s\n", spell.type);
    printf("Effect: %s\n", spell.effect);
}

void searchSpell(Spell spells[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcasecmp(spells[i].name, name) == 0) {
            displaySpell(spells[i]);
            return;
        }
    }
    printf("Alas! The spell '%s' is not found in this tome.\n", name);
}

void printSpellIndex(Spell spells[], int count) {
    printf("\n=== Spell Index ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, spells[i].name);
    }
    printf("====================\n");
}