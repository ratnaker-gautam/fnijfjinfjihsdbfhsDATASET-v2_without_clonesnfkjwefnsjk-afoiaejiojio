//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THEORIES 10

// Structure to hold a conspiracy theory
typedef struct {
    char name[50];
    char description[200];
} ConspiracyTheory;

// Function to generate a random number between min and max
int randrange(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(NULL));
    ConspiracyTheory theories[NUM_THEORIES];

    // Initialize some happy conspiracy theories
    strcpy(theories[0].name, "The Happiness Hormone Heist");
    strcpy(theories[0].description, "They say that big pharma has been secretly stealing our happiness hormones and selling them back to us in pills! But fear not, for every time you smile, a unicorn releases a new batch of joy into the world!");

    strcpy(theories[1].name, "The Rainbow Watermelon Conspiracy");
    strcpy(theories[1].description, "Have you ever noticed that watermelons are always red on the outside and pink on the inside? It's a government cover-up to hide the fact that they're really rainbow-colored on the inside! But don't worry, the happiness-inducing rainbows will protect us all!");

    strcpy(theories[2].name, "The Secret Chocolate Society");
    strcpy(theories[2].description, "Chocolate is actually a secret ingredient that the ancient Mayans used to keep their people happy and loyal. But the chocolate-loving aliens have returned to Earth to claim their precious supply, so eat up and join the resistance!");

    // Generate random theories
    for (int i = 3; i < NUM_THEORIES; i++) {
        int name_length = randrange(5, 30);
        int desc_length = randrange(50, 200);

        // Generate random theory name
        for (int j = 0; j < name_length; j++) {
            theories[i].name[j] = 'A' + randrange(0, 25);
            theories[i].name[j + 1] = '\0';
        }

        // Generate random theory description
        for (int j = 0; j < desc_length; j++) {
            theories[i].description[j] = 'A' + randrange(0, 25);
            theories[i].description[j + 1] = ' ';
        }
        theories[i].description[desc_length] = '\0';

        // Add some happy elements to the description
        strcat(theories[i].description, "And don't forget, every time you laugh, a fairy grants a wish to a child in need!");
    }

    // Print out a random conspiracy theory
    int index = randrange(0, NUM_THEORIES - 1);
    printf("Conspiracy Theory:\nName: %s\nDescription:\n%s\n", theories[index].name, theories[index].description);

    return 0;
}