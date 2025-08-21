//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARACTERS 10
#define MAX_NAME_LENGTH 30
#define MAX_ATTRIBUTES 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char interests[MAX_ATTRIBUTES][MAX_NAME_LENGTH];
    int interestCount;
} Character;

void initializeCharacter(Character* character, const char* name, int age, char interests[][MAX_NAME_LENGTH], int interestCount) {
    strncpy(character->name, name, MAX_NAME_LENGTH);
    character->age = age;
    character->interestCount = interestCount;
    for (int i = 0; i < interestCount; i++) {
        strncpy(character->interests[i], interests[i], MAX_NAME_LENGTH);
    }
}

int calculateCompatibility(Character* char1, Character* char2) {
    int score = 0;

    // Age compatibility (within 5 years)
    if (abs(char1->age - char2->age) <= 5) {
        score += 10;
    }

    // Interest matching
    for (int i = 0; i < char1->interestCount; i++) {
        for (int j = 0; j < char2->interestCount; j++) {
            if (strcmp(char1->interests[i], char2->interests[j]) == 0) {
                score += 5; // 5 points for each matching interest
            }
        }
    }

    return score;
}

void findPerfectMatch(Character* characters, int count) {
    int maxScore = -1;
    Character* bestMatch1 = NULL;
    Character* bestMatch2 = NULL;

    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            int score = calculateCompatibility(&characters[i], &characters[j]);
            if (score > maxScore) {
                maxScore = score;
                bestMatch1 = &characters[i];
                bestMatch2 = &characters[j];
            }
        }
    }

    if (bestMatch1 && bestMatch2) {
        printf("In the grand tale of love, the perfect match is between %s (age %d) and %s (age %d) with a compatibility score of %d.\n",
               bestMatch1->name, bestMatch1->age, bestMatch2->name, bestMatch2->age, maxScore);
    } else {
        printf("Alas! No perfect matches found in this realm.\n");
    }
}

int main() {
    Character characters[MAX_CHARACTERS];
    
    char interests1[][MAX_NAME_LENGTH] = {"reading", "traveling", "cooking"};
    initializeCharacter(&characters[0], "Juliet", 25, interests1, 3);
    
    char interests2[][MAX_NAME_LENGTH] = {"writing", "dance", "cooking"};
    initializeCharacter(&characters[1], "Romeo", 24, interests2, 3);
    
    char interests3[][MAX_NAME_LENGTH] = {"coding", "gardening", "reading"};
    initializeCharacter(&characters[2], "Ophelia", 27, interests3, 3);

    char interests4[][MAX_NAME_LENGTH] = {"sports", "traveling", "reading"};
    initializeCharacter(&characters[3], "Hamlet", 29, interests4, 3);

    char interests5[][MAX_NAME_LENGTH] = {"music", "cinema", "traveling"};
    initializeCharacter(&characters[4], "Desdemona", 23, interests5, 3);

    printf("Gather around, for we embark on a journey to find our beloved matches!\n");
    findPerfectMatch(characters, 5);
    
    return 0;
}