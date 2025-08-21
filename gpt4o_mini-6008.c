//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CATS 10
#define BOWLS 5

typedef enum {
    HUNGRY,
    FULL
} CatStatus;

typedef struct {
    char name[20];
    CatStatus status;
} Cat;

void feedCat(Cat* cat) {
    if (cat->status == HUNGRY) {
        printf("Feeding %s the fabulous feline...\n", cat->name);
        cat->status = FULL;
        printf("%s is now full! Meow!\n", cat->name);
    } else {
        printf("%s isn't hungry right now! Maybe later!\n", cat->name);
    }
}

void meowAtStranger(Cat* cat) {
    printf("%s sees a stranger... MEOW!!!\n", cat->name);
}

void scratchFurniture(Cat* cat) {
    printf("%s is scratching the furniture! Bad kitty!\n", cat->name);
}

void talkToCats(Cat cats[], int numCats) {
    for (int i = 0; i < numCats; i++) {
        if (cats[i].status == HUNGRY) {
            printf("%s meows: 'Feed me, hooman!'\n", cats[i].name);
        } else {
            printf("%s meows: 'I'm too full for shenanigans right now!'\n", cats[i].name);
        }
    }
}

void addRandomCat(Cat cats[], int* numCats) {
    if (*numCats < MAX_CATS) {
        const char* names[] = {"Whiskers", "Fluffy", "Mr. Snuggles", "Paw Print", "Sir Meows-a-Lot", 
                               "Kitty McFluff", "Catticus Finch", "Catniss Everclean", 
                               "Purrlock Holmes", "Furball McGee"};
        int randomIndex = rand() % 10;
        Cat newCat = {0};

        snprintf(newCat.name, sizeof(newCat.name), "%s", names[randomIndex]);
        newCat.status = HUNGRY;
        cats[(*numCats)++] = newCat;
        
        printf("Introducing a new cat: %s! The feline force has grown!\n", newCat.name);
    } else {
        printf("We have enough cats! Stop hoarding them!\n");
    }
}

void simulateDay(Cat cats[], int numCats) {
    for (int i = 0; i < numCats; i++) {
        int action = rand() % 3;

        switch(action) {
            case 0:
                feedCat(&cats[i]);
                break;
            case 1:
                meowAtStranger(&cats[i]);
                break;
            case 2:
                scratchFurniture(&cats[i]);
                break;
        }
    }
}

int main() {
    srand(time(NULL));
    Cat cats[MAX_CATS];
    int numCats = 0;

    printf("Welcome to the world of cats! Today's agenda:\n\n");
    
    for (int day = 1; day <= 5; day++) { // Five days of feline festivities!
        printf("Day %d: Let's see what our cats are up to!\n", day);
        
        // Add a random cat each day
        addRandomCat(cats, &numCats);
        
        // Let the cats do their thing
        simulateDay(cats, numCats);
        
        // Cats have a discussion about their experiences
        printf("\nTime for a cat discussion!\n");
        talkToCats(cats, numCats);

        printf("\nCat-tastrophe has struck, time to go home!\n\n");
    }

    printf("Our cat gathering was a success!\n");
    printf("End of the cat show. Meow for now!\n");

    return 0;
}