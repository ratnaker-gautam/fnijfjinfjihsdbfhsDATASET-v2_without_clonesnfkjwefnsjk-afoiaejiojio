//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

void initialize_fortunes(char fortunes[MAX_FORTUNES][MAX_LENGTH]) {
    strcpy(fortunes[0], "You will find happiness in unexpected places.");
    strcpy(fortunes[1], "A new opportunity will soon present itself.");
    strcpy(fortunes[2], "Someone will surprise you with a wonderful gift.");
    strcpy(fortunes[3], "This is the year of transformation for you.");
    strcpy(fortunes[4], "Your hard work will pay off very soon.");
    strcpy(fortunes[5], "Do not fear change; embrace it and grow.");
    strcpy(fortunes[6], "A secret admirer is thinking of you.");
    strcpy(fortunes[7], "Traveling will bring you inspiration.");
    strcpy(fortunes[8], "An important decision awaits you.");
    strcpy(fortunes[9], "A pleasant surprise is in store for you.");
}

void draw_fortune(char fortunes[MAX_FORTUNES][MAX_LENGTH]) {
    int random_index = rand() % MAX_FORTUNES;
    printf("Your fortune: %s\n", fortunes[random_index]);
}

void display_menu() {
    printf("Welcome to the C Automated Fortune Teller!\n");
    printf("1. Get your fortune\n");
    printf("2. View all fortunes\n");
    printf("3. Exit\n");
}

void view_all_fortunes(char fortunes[MAX_FORTUNES][MAX_LENGTH]) {
    printf("Here are all the fortunes available:\n");
    for (int i = 0; i < MAX_FORTUNES; i++) {
        printf("%d: %s\n", i + 1, fortunes[i]);
    }
}

int main() {
    char fortunes[MAX_FORTUNES][MAX_LENGTH];
    int choice;

    // Initialize random seed
    srand(time(NULL));

    // Initialize fortunes
    initialize_fortunes(fortunes);

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                draw_fortune(fortunes);
                break;
            case 2:
                view_all_fortunes(fortunes);
                break;
            case 3:
                printf("Thank you for using the C Automated Fortune Teller!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }

        printf("\n");
    }

    return 0;
}