//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
};

void load_fortunes(struct fortune fortunes[MAX_FORTUNES]) {
    FILE *file = fopen("fortunes.txt", "r");
    int count = 0;

    if (file == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    while (fscanf(file, "%s\n", fortunes[count].text)!= EOF && count < MAX_FORTUNES) {
        count++;
    }

    fclose(file);
}

void print_fortune(struct fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    srand(time(NULL));

    struct fortune fortunes[MAX_FORTUNES];
    load_fortunes(fortunes);

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a random fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int index = rand() % MAX_FORTUNES;
                print_fortune(fortunes[index]);
                break;
            case 2:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice!= 2);

    return 0;
}