//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void display_periodic_table() {
    char element[3];
    int number = 1;

    printf("Element\t\t\tNumber\n");
    printf("---------------\t\t---\n");

    for (int i = 0; i < 118; i++) {
        printf("%s\t\t\t%d\n", element, number);
        number++;
        getchar(); // Simulate user input delay
    }
}

void ask_question(int question_number, char* answer) {
    int user_input = 0;
    printf("Question %d:\t", question_number);
    printf("%s -> ", answer);
    scanf("%d", &user_input);
    printf("\n");
}

int main() {
    char element[3];
    int number = 1;

    display_periodic_table();

    while (1) {
        int user_choice = 0;
        printf("Press 1 to see the table\n");
        printf("Press 2 to start the quiz\n");
        printf("Press 3 to exit\n");
        scanf("%d", &user_choice);

        switch (user_choice) {
            case 1:
                display_periodic_table();
                break;
            case 2:
                int question_number = 1;
                while (1) {
                    ask_question(question_number++, "Element");
                    ask_question(question_number++, "Number");
                    ask_question(question_number++, "Symbol");
                    ask_question(question_number++, "Name");
                }
                break;
            case 3:
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}