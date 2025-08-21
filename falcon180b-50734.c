//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory conspiracies[MAX_CONSPIRACIES];

void generate_theories() {
    int i;
    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        conspiracies[i] = (ConspiracyTheory) {
           .name = (char *)malloc(20),
           .description = (char *)malloc(200)
        };
        sprintf(conspiracies[i].name, "Theory #%d", i + 1);
        sprintf(conspiracies[i].description, "Lorem ipsum dolor sit amet, consectetur adipiscing elit. "
                                              "Nullam euismod semper dolor quis congue. "
                                              "Donec vel libero vel sem molestie eleifend. "
                                              "Nunc vitae libero non velit eleifend tincidunt. "
                                              "Nulla facilisi. Sed ac nisl vitae libero bibendum "
                                              "dignissim. Sed vel libero vitae mauris tincidunt "
                                              "porttitor. Proin eget sapien vel velit porttitor "
                                              "varius quis id mauris. Sed ac libero sit amet "
                                              "massa lobortis dictum vel non velit. ");
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    generate_theories();

    int choice;
    do {
        printf("Welcome to the Random Conspiracy Theory Generator!\n");
        printf("Please choose an option:\n");
        printf("1. Generate a new theory\n");
        printf("2. View all theories\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                generate_theories();
                break;
            case 2:
                printf("Here are all the conspiracy theories:\n");
                int j;
                for (j = 0; j < MAX_CONSPIRACIES; j++) {
                    printf("%s: %s\n", conspiracies[j].name, conspiracies[j].description);
                }
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option.\n");
        }
    } while (choice!= 3);

    return 0;
}