//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_LENGTH 256

// Function to load fortunes from a configuration file
int load_fortunes(const char *filename, char fortunes[MAX_FORTUNES][MAX_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open configuration file");
        return -1;
    }

    int count = 0;
    while (count < MAX_FORTUNES && fgets(fortunes[count], MAX_LENGTH, file)) {
        fortunes[count][strcspn(fortunes[count], "\n")] = '\0'; // Remove newline
        count++;
    }

    fclose(file);
    return count;
}

// Function to get a random fortune
void get_random_fortune(char fortunes[MAX_FORTUNES][MAX_LENGTH], int count) {
    if (count == 0) {
        printf("No fortunes available to display.\n");
        return;
    }

    srand(time(0));
    int index = rand() % count;
    printf("Your fortune: %s\n", fortunes[index]);
}

int main() {
    char fortunes[MAX_FORTUNES][MAX_LENGTH];
    int fortune_count = load_fortunes("fortunes.txt", fortunes);

    if (fortune_count < 0) return EXIT_FAILURE;

    int choice;
    do {
        printf("\n-- Fortune Teller Menu --\n");
        printf("1. Get a fortune\n");
        printf("2. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                get_random_fortune(fortunes, fortune_count);
                break;
            case 2:
                printf("Thank you for visiting the fortune teller. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 2);

    return EXIT_SUCCESS;
}