//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PERIODS 5
#define DESCRIPTION_LENGTH 256

typedef struct {
    char name[50];
    char description[DESCRIPTION_LENGTH];
} TimePeriod;

void initializeTimePeriods(TimePeriod periods[]) {
    strcpy(periods[0].name, "Ancient Egypt");
    strcpy(periods[0].description, "Explore the pyramids and meet pharaohs of the Nile.");

    strcpy(periods[1].name, "Medieval Europe");
    strcpy(periods[1].description, "Experience knightly battles, castles, and the plague.");

    strcpy(periods[2].name, "The Roaring Twenties");
    strcpy(periods[2].description, "Jazz music, flappers, and the rise of the modern age.");

    strcpy(periods[3].name, "1960s Counterculture");
    strcpy(periods[3].description, "Be part of the civil rights movement and enjoy the music of a generation.");

    strcpy(periods[4].name, "Near Future (2050)");
    strcpy(periods[4].description, "Experience technological advancements and the impact of AI on society.");
}

void displayMenu(TimePeriod periods[], int count) {
    printf("\n*** Time Travel Simulator ***\n");
    printf("Select a time period to visit:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, periods[i].name);
    }
    printf("%d. Exit\n", count + 1);
}

void explorePeriod(TimePeriod period) {
    printf("\nYou have traveled to %s!\n", period.name);
    printf("Description: %s\n", period.description);
    printf("What would you like to do here? Reflect on your journey.\n");
}

void reflectOnExperience(char *experience) {
    printf("\nYour reflection: %s\n", experience);
    printf("Thank you for sharing your thoughts!\n");
}

int main() {
    TimePeriod periods[MAX_PERIODS];
    initializeTimePeriods(periods);

    int choice;
    char experience[DESCRIPTION_LENGTH];

    while (1) {
        displayMenu(periods, MAX_PERIODS);
        printf("Enter your choice (1-%d): ", MAX_PERIODS + 1);
        scanf("%d", &choice);

        if (choice < 1 || choice > MAX_PERIODS + 1) {
            printf("Invalid choice, please try again.\n");
            continue;
        } else if (choice == MAX_PERIODS + 1) {
            printf("Thank you for using the Time Travel Simulator. Safe travels!\n");
            break;
        }

        explorePeriod(periods[choice - 1]);
        printf("How did this experience make you feel? Share your thoughts (max %d characters): ", DESCRIPTION_LENGTH - 1);
        getchar(); // Consume newline character left by scanf.
        fgets(experience, DESCRIPTION_LENGTH, stdin);
        experience[strcspn(experience, "\n")] = 0; // Remove newline character.
        reflectOnExperience(experience);
    }

    return 0;
}