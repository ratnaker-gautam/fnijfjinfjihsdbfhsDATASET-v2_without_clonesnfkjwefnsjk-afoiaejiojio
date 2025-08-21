//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print the ASCII art
void print_ascii_art(char* art) {
    printf("%s\n", art);
}

// Function to generate a random ASCII art
void generate_random_art(int length) {
    char* art = malloc(length + 1);
    art[length] = '\0';

    int i;
    for (i = 0; i < length; i++) {
        art[i] = ('A' + rand() % 26);
    }

    print_ascii_art(art);
}

int main() {
    srand(time(NULL));

    int choice;
    while (1) {
        printf("Enter your choice:\n");
        printf("1. Generate a random ASCII art\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int length;
                printf("Enter the length of the ASCII art: ");
                scanf("%d", &length);
                generate_random_art(length);
                break;

            case 2:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

// End of program