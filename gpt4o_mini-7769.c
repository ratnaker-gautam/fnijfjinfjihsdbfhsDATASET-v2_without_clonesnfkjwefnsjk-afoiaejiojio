//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SCENES 10
#define MAX_CHARACTERS 5

typedef struct {
    char name[30];
    char line[100];
} Character;

typedef struct {
    int year;
    char description[100];
    Character characters[MAX_CHARACTERS];
    int characterCount;
} Scene;

void initializeScene(Scene *scene, int year, const char *description) {
    scene->year = year;
    strcpy(scene->description, description);
    scene->characterCount = 0;
}

void addCharacterToScene(Scene *scene, const char *name, const char *line) {
    if (scene->characterCount < MAX_CHARACTERS) {
        strcpy(scene->characters[scene->characterCount].name, name);
        strcpy(scene->characters[scene->characterCount].line, line);
        scene->characterCount++;
    }
}

void displayScene(Scene *scene) {
    printf("Year: %d\n", scene->year);
    printf("Scene: %s\n", scene->description);
    for (int i = 0; i < scene->characterCount; i++) {
        printf("%s: \"%s\"\n", scene->characters[i].name, scene->characters[i].line);
    }
    printf("\n");
}

void timeTravel(int destinationYear) {
    printf("Time traveling to the year %d...\n", destinationYear);
    sleep(2);
}

int main() {
    Scene scenes[MAX_SCENES];
    int sceneCount = 0;

    // Initialize scenes
    initializeScene(&scenes[sceneCount++], 1595, "In Verona, love blooms amidst feud");
    addCharacterToScene(&scenes[0], "Romeo", "But, soft! What light through yonder window breaks?");
    addCharacterToScene(&scenes[0], "Juliet", "O Romeo, Romeo! wherefore art thou Romeo?");
    
    initializeScene(&scenes[sceneCount++], 1596, "The Capulet Ball, a fateful encounter");
    addCharacterToScene(&scenes[1], "Romeo", "How do I love thee? Let me count the ways.");
    addCharacterToScene(&scenes[1], "Juliet", "My only love sprung from my only hate!");

    initializeScene(&scenes[sceneCount++], 1597, "The secret marriage of two star-crossed lovers");
    addCharacterToScene(&scenes[2], "Friar Laurence", "Wisely and slow. They stumble that run fast.");
    addCharacterToScene(&scenes[2], "Romeo", "I take thee at thy word: Call me but love, and I'll be new baptized.");

    initializeScene(&scenes[sceneCount++], 1598, "Tragic encounters and misunderstandings");
    addCharacterToScene(&scenes[3], "Tybalt", "What, drawn, and talk of peace! I hate the word.");
    addCharacterToScene(&scenes[3], "Romeo", "I do protest, I never injured thee.");

    initializeScene(&scenes[sceneCount++], 1599, "The poison and the tomb");
    addCharacterToScene(&scenes[4], "Juliet", "O happy dagger! This is thy sheath.");
    addCharacterToScene(&scenes[4], "Romeo", "Here's to my love!");

    // Time travel with scenes
    for (int i = 0; i < sceneCount; i++) {
        timeTravel(scenes[i].year);
        displayScene(&scenes[i]);
    }

    // The Fated End
    printf("Thus with a kiss, I die. Their love was not in vain; for Montague and Capulet shall find peace.\n");

    return 0;
}