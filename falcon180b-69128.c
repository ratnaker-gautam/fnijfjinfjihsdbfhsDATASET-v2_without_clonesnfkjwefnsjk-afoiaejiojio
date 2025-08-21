//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes;

void load_fortunes(void) {
    FILE *file;
    char line[MAX_FORTUNE_LENGTH];
    int i = 0;

    file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_FORTUNE_LENGTH, file)!= NULL && i < MAX_FORTUNES) {
        strcpy(fortunes[i].text, line);
        i++;
    }

    num_fortunes = i;
    fclose(file);
}

int main(void) {
    srand(time(NULL));

    load_fortunes();

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n\n");
        printf("Please choose an option:\n");
        printf("1. Get a fortune\n");
        printf("2. Add a fortune\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            get_fortune();
            break;
        case 2:
            add_fortune();
            break;
        case 3:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice, try again.\n");
        }
    } while (choice!= 3);

    return 0;
}

void get_fortune(void) {
    int index;

    index = rand() % num_fortunes;
    printf("%s\n", fortunes[index].text);
}

void add_fortune(void) {
    char input[MAX_FORTUNE_LENGTH];

    printf("Enter your fortune (max %d characters): ", MAX_FORTUNE_LENGTH - 1);
    fgets(input, MAX_FORTUNE_LENGTH, stdin);

    strcpy(fortunes[num_fortunes].text, input);
    num_fortunes++;

    printf("Fortune added successfully!\n");
}