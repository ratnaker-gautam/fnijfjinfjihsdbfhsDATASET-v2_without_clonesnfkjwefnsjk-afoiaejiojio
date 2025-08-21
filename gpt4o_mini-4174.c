//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Character {
    char name[50];
    char lines[256];
} Character;

void speak(Character *c) {
    printf("%s: %s\n", c->name, c->lines);
}

void perform_scene(const char *scene_name) {
    printf("Scene: %s\n", scene_name);
    printf("=====================\n");
}

void setup_characters(Character *romeo, Character *juliet) {
    strcpy(romeo->name, "Romeo");
    strcpy(romeo->lines, "But, soft! What light through yonder window breaks?");
    
    strcpy(juliet->name, "Juliet");
    strcpy(juliet->lines, "O, Romeo! Romeo! Wherefore art thou Romeo?");
}

int main() {
    Character romeo;
    Character juliet;

    setup_characters(&romeo, &juliet);
    
    perform_scene("The Balcony Scene");
    
    speak(&romeo);
    speak(&juliet);
    
    printf("\n[The night falls as they whisper sweet nothings]\n\n");

    perform_scene("The Tragedy Unfolds");
    
    strcpy(romeo.lines, "I must have faith; I dare not lose this love.");
    strcpy(juliet.lines, "My love is too deep, too profound to fathom.");

    speak(&romeo);
    speak(&juliet);
    
    printf("\n[Enter Tybalt, in anger and rage]\n");
    
    Character tybalt;
    strcpy(tybalt.name, "Tybalt");
    strcpy(tybalt.lines, "What, drawn, and talk of peace! I hate the word.");
    
    speak(&tybalt);
    
    printf("\n[The duel begins, shadows dance upon the walls]\n");
    
    strcpy(romeo.lines, "I will not fight thee, cousin.");
    strcpy(tybalt.lines, "Thou art a coward, Romeo!");

    speak(&romeo);
    speak(&tybalt);
    
    printf("\n[Alas, the fatal blow strikes]\n");
    
    printf("[Acting swiftly, the world fades to black]\n");
    
    // The fight ends with tragedy
    strcpy(romeo.lines, "A plague o' both your houses!");
    speak(&romeo);
    
    printf("\n[As the sun sets, they meet again in the dream world]\n");
    
    perform_scene("Eternal Love");
    
    strcpy(romeo.lines, "In death, our love lives on, sweet Juliet.");
    strcpy(juliet.lines, "Together at last, unbound by life’s cruel fate.");

    speak(&romeo);
    speak(&juliet);
    
    printf("\n[The curtains close as love conquers all in eternity]\n");

    return 0;
}