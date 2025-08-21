//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SCENES 5
#define MAX_CHARACTERS 2
#define MAX_LINES_PER_SCENE 5

typedef struct {
    char name[20];
    char lines[MAX_LINES_PER_SCENE][100];
} Character;

typedef struct {
    char title[100];
    Character characters[MAX_CHARACTERS];
    int lineCount[MAX_CHARACTERS];
} Scene;

typedef struct {
    Scene scenes[MAX_SCENES];
    int sceneCount;
} Play;

void initializePlay(Play* play) {
    strcpy(play->scenes[0].title, "Capulet's Ball");
    strcpy(play->scenes[0].characters[0].name, "Romeo");
    strcpy(play->scenes[0].characters[1].name, "Juliet");
    
    strcpy(play->scenes[0].characters[0].lines[0], "Is she a Capulet? O dear account! My life is my foe's debt.");
    strcpy(play->scenes[0].characters[1].lines[0], "Good pilgrim, you do wrong your hand too much.");
    
    play->scenes[0].lineCount[0] = 1;
    play->scenes[0].lineCount[1] = 1;
    
    strcpy(play->scenes[1].title, "The Balcony Scene");
    strcpy(play->scenes[1].characters[0].name, "Romeo");
    strcpy(play->scenes[1].characters[1].name, "Juliet");
    
    strcpy(play->scenes[1].characters[0].lines[0], "But, soft! What light through yonder window breaks?");
    strcpy(play->scenes[1].characters[1].lines[0], "O Romeo, Romeo! Wherefore art thou Romeo?");
    
    play->scenes[1].lineCount[0] = 1;
    play->scenes[1].lineCount[1] = 1;

    play->sceneCount = 2;
}

void timeTravel(Play* play, int sceneIndex) {
    if (sceneIndex >= 0 && sceneIndex < play->sceneCount) {
        printf("You have traveled to the scene: %s\n\n", play->scenes[sceneIndex].title);
        for (int i = 0; i < MAX_CHARACTERS; i++) {
            if (play->scenes[sceneIndex].lineCount[i] > 0) {
                for (int j = 0; j < play->scenes[sceneIndex].lineCount[i]; j++) {
                    printf("%s: %s\n", play->scenes[sceneIndex].characters[i].name, 
                           play->scenes[sceneIndex].characters[i].lines[j]);
                }
            }
        }
    } else {
        printf("This scene does not exist in our time travel journey.\n");
    }
}

void displayMenu() {
    printf("\nTime Travel Simulator - A Play of Love\n");
    printf("Choose a scene to travel to:\n");
    printf("1. Capulet's Ball\n");
    printf("2. The Balcony Scene\n");
    printf("0. Exit\n");
}

int main() {
    Play play;
    initializePlay(&play);
    
    int choice = -1;
    while (choice != 0) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                timeTravel(&play, 0);
                break;
            case 2:
                timeTravel(&play, 1);
                break;
            case 0:
                printf("Farewell, sweet love!\n");
                break;
            default:
                printf("Alas, an invalid choice! Choose wisely.\n");
                break;
        }
    }
    
    return 0;
}