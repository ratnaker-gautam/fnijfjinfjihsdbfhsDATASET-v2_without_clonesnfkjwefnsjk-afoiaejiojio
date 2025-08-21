//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void displayWelcome() {
    printf("***********************************\n");
    printf("      Welcome to the Tranquil Forest Adventure\n");
    printf("***********************************\n");
}

void enterForest() {
    printf("You enter a calm, quiet forest. The sun filters through the leaves,\n");
    printf("creating a mosaic of light on the soft earth beneath your feet.\n");
    printf("Paths branch out in front of you.\n");
    printf("Will you go (1) left towards the stream, (2) right towards the hill, or (3) straight ahead?\n");
}

void exploreStream() {
    printf("\nYou walk towards the gentle sound of flowing water.\n");
    printf("You arrive at a serene stream with crystal clear water.\n");
    printf("Do you want to (1) sit and relax by the stream or (2) look for fish?\n");
}

void relaxByStream() {
    printf("\nYou take a moment to sit by the stream. The sound of water calms your mind.\n");
    printf("You feel at peace with nature. After a while, you decide to:\n");
    printf("(1) Go back to the forest path or (2) explore upstream.\n");
}

void lookForFish() {
    printf("\nYou kneel down and look into the water. Small fish swim past you,\n");
    printf("glimmering like gems in the sunlight.\n");
    printf("Will you try to catch one (1) or go back (2)?\n");
}

void exploreHill() {
    printf("\nClimbing the hill, you feel the gentle breeze on your face.\n");
    printf("At the top, you find a breathtaking view of the forest.\n");
    printf("Will you (1) take a break and enjoy the view, or (2) look for wildlife?\n");
}

void restOnHill() {
    printf("\nYou sit on the grass, taking in the beauty of the world around you.\n");
    printf("The tranquility of the moment fills you with a sense of joy.\n");
    printf("After some time, you decide to head back to the forest path.\n");
}

void lookForWildlife() {
    printf("\nYou quietly observe the area, hoping to spot some animals.\n");
    printf("You see a deer drinking from a distant pond, a peaceful sight.\n");
    printf("After a while, you decide to (1) head back or (2) try to get closer.\n");
}

void exploreStraight() {
    printf("\nYou walk straight ahead, deeper into the forest.\n");
    printf("The trees become denser, and the sounds of nature surround you.\n");
    printf("Do you (1) climb a tree for a better view or (2) continue walking?\n");
}

void climbTree() {
    printf("\nYou climb a sturdy tree and look out over the forest.\n");
    printf("From up high, it's breathtaking! You spot the stream and the hill.\n");
    printf("Feeling accomplished, you decide to climb down and (1) go back to the path or (2) explore further.\n");
}

void continueWalking() {
    printf("\nYou walk deeper into the woods, feeling adventurous.\n");
    printf("As you progress, the forest grows denser and quieter.\n");
    printf("Suddenly, you come across a narrow cave entrance. Will you (1) enter the cave or (2) go back?\n");
}

void enterCave() {
    printf("\nInside the cave, the air is cool and damp.\n");
    printf("You can hear the echoes of your movements.\n");
    printf("You have two options: (1) explore deeper or (2) return to the forest.\n");
}

void caveExploration() {
    printf("\nYou venture deeper into the cave and discover a hidden chamber.\n");
    printf("In the center, you see a glowing crystal. It emits a soothing light.\n");
    printf("Do you (1) touch the crystal or (2) leave it alone and return?\n");
}

void touchCrystal() {
    printf("\nAs you touch the crystal, you feel a warm sensation.\n");
    printf("Suddenly, images of the forest's past fill your mind. You have connected with nature.\n");
    printf("You feel a sense of fulfillment as you decide to leave the cave and cherish this moment.\n");
}

void leaveCrystal() {
    printf("\nYou decide to leave the crystal undisturbed, respecting its mystery.\n");
    printf("You return to the forest, grateful for your adventure.\n");
}

int main() {
    char choice[3];
    displayWelcome();
    enterForest();

    while (1) {
        printf("Your choice: ");
        fgets(choice, sizeof(choice), stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            exploreStream();
            fgets(choice, sizeof(choice), stdin);
            if (strcmp(choice, "1\n") == 0) {
                relaxByStream();
                fgets(choice, sizeof(choice), stdin);
                if (strcmp(choice, "1\n") == 0) {
                    break;
                } else {
                    exploreStream(); // Loop back to explore the stream
                }
            } else {
                lookForFish();
            }
        } else if (strcmp(choice, "2\n") == 0) {
            exploreHill();
            fgets(choice, sizeof(choice), stdin);
            if (strcmp(choice, "1\n") == 0) {
                restOnHill();
                break;
            } else {
                lookForWildlife();
            }
        } else if (strcmp(choice, "3\n") == 0) {
            exploreStraight();
            fgets(choice, sizeof(choice), stdin);
            if (strcmp(choice, "1\n") == 0) {
                climbTree();
            } else {
                continueWalking();
            }
        } else {
            printf("Invalid choice. Please select (1), (2), or (3).\n");
        }
    }

    printf("\nThank you for playing! May your journey in nature continue to bring you peace.\n");
    return 0;
}