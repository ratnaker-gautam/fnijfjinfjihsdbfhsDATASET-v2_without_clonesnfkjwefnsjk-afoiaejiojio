//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
};

void generate_fortunes(struct fortune fortunes[MAX_FORTUNES]) {
    FILE *fortunes_file;
    char line[MAX_FORTUNE_LENGTH];
    int num_fortunes = 0;

    fortunes_file = fopen("fortunes.txt", "r");
    if (fortunes_file == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_FORTUNE_LENGTH, fortunes_file)!= NULL) {
        strcpy(fortunes[num_fortunes].text, line);
        num_fortunes++;
    }

    fclose(fortunes_file);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    int choice;
    char input[MAX_FORTUNE_LENGTH];

    srand(time(NULL));
    generate_fortunes(fortunes);

    while (1) {
        printf("Enter your name: ");
        fgets(input, MAX_FORTUNE_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        printf("Welcome, %s! What would you like to do?\n", input);
        printf("1. Get a fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Your fortune is: %s\n", fortunes[rand() % MAX_FORTUNES].text);
                break;
            case 2:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}