//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

int main() {
    int choice;
    char again = 'y';

    while (again == 'y' || again == 'Y') {
        printf("Welcome to the Periodic Table Quiz!\n");
        printf("Please choose an option:\n");
        printf("1. Start the quiz\n");
        printf("2. View the periodic table\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int score = 0;
                char answer;
                int numQuestions = 10;

                for (int i = 0; i < numQuestions; i++) {
                    printf("Question %d:\n", i + 1);
                    printf("What is the symbol for element %d?\n", i + 1);

                    scanf(" %c", &answer);

                    if (answer == ('A' + i)) {
                        score++;
                    }
                }

                printf("You scored %d out of %d questions correct.\n", score, numQuestions);
                break;

            case 2:
                printf("Sorry, this feature is not yet implemented.\n");
                break;

            case 3:
                printf("Thank you for playing!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

        printf("Would you like to continue? (y/n): ");
        scanf(" %c", &again);
    }

    return 0;
}