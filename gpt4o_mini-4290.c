//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define BUFFER_SIZE 256

// Function to load fortunes from a file
int load_fortunes(const char *filename, char fortunes[][BUFFER_SIZE]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open the fortunes file");
        return -1;
    }

    int count = 0;
    while (count < MAX_FORTUNES && fgets(fortunes[count], BUFFER_SIZE, file)) {
        fortunes[count][strcspn(fortunes[count], "\n")] = 0; // Remove newline
        count++;
    }

    fclose(file);
    return count;
}

// Function to display a fortune
void display_fortune(const char *fortune) {
    printf("Your fortune: %s\n", fortune);
}

// Function to generate a random fortune
void generate_fortune(char fortunes[][BUFFER_SIZE], int count) {
    if (count <= 0) {
        printf("No fortunes available.\n");
        return;
    }

    int random_index = rand() % count;
    display_fortune(fortunes[random_index]);
}

// Function to get user input for repeat choice
char get_user_choice() {
    char choice;
    printf("Do you want to know another fortune? (y/n): ");
    while (1) {
        choice = getchar();
        while (getchar() != '\n'); // Clear buffer
        if (choice == 'y' || choice == 'n') {
            return choice;
        }
        printf("Invalid choice. Please enter 'y' or 'n': ");
    }
}

int main() {
    srand(time(NULL));
    char fortunes[MAX_FORTUNES][BUFFER_SIZE];
    int fortune_count = load_fortunes("fortunes.txt", fortunes);
    
    if (fortune_count < 0) {
        return 1; // Exit if fortunes could not be loaded
    }

    do {
        generate_fortune(fortunes, fortune_count);
    } while (get_user_choice() == 'y');

    printf("Thank you for visiting the Automated Fortune Teller. Goodbye!\n");
    return 0;
}