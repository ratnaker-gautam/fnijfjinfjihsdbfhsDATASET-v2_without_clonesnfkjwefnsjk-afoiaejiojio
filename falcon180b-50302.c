//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

int main() {
    char *strings[MAX_SIZE];
    int num_strings = 0;
    int i;

    printf("Welcome to the Happy RAM Usage Monitor!\n");
    printf("Let's start monitoring your RAM usage!\n");

    for (i = 0; i < MAX_SIZE; i++) {
        strings[i] = NULL;
    }

    while (1) {
        printf("\nPress 1 to add a string.\n");
        printf("Press 2 to remove a string.\n");
        printf("Press 3 to display the current RAM usage.\n");
        printf("Press 4 to exit.\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter a string: ");
            char *new_string = (char *) malloc(100 * sizeof(char));
            scanf("%s", new_string);

            if (num_strings >= MAX_SIZE) {
                printf("Sorry, you have reached the maximum number of strings!\n");
            } else {
                strings[num_strings] = new_string;
                num_strings++;
            }
            break;

        case 2:
            printf("Enter the index of the string you want to remove: ");
            int index;
            scanf("%d", &index);

            if (index < 0 || index >= num_strings) {
                printf("Invalid index!\n");
            } else {
                free(strings[index]);
                strings[index] = NULL;
                num_strings--;
            }
            break;

        case 3:
            printf("Current RAM usage: %d bytes\n", sizeof(strings));
            break;

        case 4:
            printf("Thank you for using the Happy RAM Usage Monitor!\n");
            return 0;

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}