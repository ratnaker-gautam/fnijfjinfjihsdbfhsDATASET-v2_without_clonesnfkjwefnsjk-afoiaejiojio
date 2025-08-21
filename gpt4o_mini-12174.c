//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGES 5
#define MAX_NAME_LENGTH 50
#define IMAGE_DATA_SIZE 100
#define CLASSIFICATION_COUNT 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char attributes[IMAGE_DATA_SIZE];
} Image;

typedef struct {
    char classification[MAX_NAME_LENGTH];
    char characteristics[CLASSIFICATION_COUNT][MAX_NAME_LENGTH];
} Classifier;

void init_images(Image images[]) {
    strcpy(images[0].name, "Mickey");
    strcpy(images[0].attributes, "Mouse, cartoon, cheerful");

    strcpy(images[1].name, "SpongeBob");
    strcpy(images[1].attributes, "Bob, sea, funny");

    strcpy(images[2].name, "Naruto");
    strcpy(images[2].attributes, "Ninja, orange, determined");

    strcpy(images[3].name, "Homer");
    strcpy(images[3].attributes, "Simpson, yellow, lazy");

    strcpy(images[4].name, "Shrek");
    strcpy(images[4].attributes, "Ogre, green, grumpy");
}

void init_classifier(Classifier *classifier) {
    strcpy(classifier[0].classification, "Cartoon Characters");
    strcpy(classifier[0].characteristics[0], "Cute");
    strcpy(classifier[0].characteristics[1], "Funny");
    strcpy(classifier[0].characteristics[2], "Animated");

    strcpy(classifier[1].classification, "Action Heroes");
    strcpy(classifier[1].characteristics[0], "Brave");
    strcpy(classifier[1].characteristics[1], "Sassy");
    strcpy(classifier[1].characteristics[2], "Determined");

    strcpy(classifier[2].classification, "Incredible Creatures");
    strcpy(classifier[2].characteristics[0], "Weird");
    strcpy(classifier[2].characteristics[1], "Amazing");
    strcpy(classifier[2].characteristics[2], "Outrageous");
}

void classify_image(const Image *image, const Classifier classifiers[]) {
    printf("Classifying image of: %s\n", image->name);
    
    if (strstr(image->attributes, "cartoon") || strstr(image->attributes, "cheerful")) {
        printf("Classification: %s\n", classifiers[0].classification);
        printf("Characteristics: ");
        for (int i = 0; i < CLASSIFICATION_COUNT; i++) {
            printf("%s ", classifiers[0].characteristics[i]);
        }
        printf("\n\n");
    } else if (strstr(image->attributes, "ninja") || strstr(image->attributes, "determined")) {
        printf("Classification: %s\n", classifiers[1].classification);
        printf("Characteristics: ");
        for (int i = 0; i < CLASSIFICATION_COUNT; i++) {
            printf("%s ", classifiers[1].characteristics[i]);
        }
        printf("\n\n");
    } else if (strstr(image->attributes, "ogre") || strstr(image->attributes, "green")) {
        printf("Classification: %s\n", classifiers[2].classification);
        printf("Characteristics: ");
        for (int i = 0; i < CLASSIFICATION_COUNT; i++) {
            printf("%s ", classifiers[2].characteristics[i]);
        }
        printf("\n\n");
    } else {
        printf("Classification: Unknown Character! Needs more popcorn!\n\n");
    }
}

int main() {
    Image images[MAX_IMAGES];
    Classifier classifiers[CLASSIFICATION_COUNT];
    
    init_images(images);
    init_classifier(classifiers);

    printf("Welcome to the Cartoon Character Image Classification System!\n");
    printf("---------------------------------------------------\n");

    for (int i = 0; i < MAX_IMAGES; i++) {
        classify_image(&images[i], classifiers);
    }

    printf("Hope you found your favorite character!\n");
    printf("---------------------------------------------------\n");
    return 0;
}