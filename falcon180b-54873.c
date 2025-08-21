//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 50
#define MAX_LENGTH 80

struct fortune {
    char text[MAX_LENGTH];
    int length;
};

void generate_fortunes(void) {
    FILE *file;
    char filename[20] = "fortunes.txt";
    struct fortune fortunes[NUM_FORTUNES];
    int i, j, k;

    file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not create fortunes file.\n");
        exit(1);
    }

    for (i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].length = rand() % MAX_LENGTH + 1;
        for (j = 0; j < fortunes[i].length; j++) {
            fortunes[i].text[j] = rand() % 26 + 'a';
        }
        fortunes[i].text[fortunes[i].length] = '\0';
        fprintf(file, "%s\n", fortunes[i].text);
    }

    fclose(file);
}

void read_fortunes(void) {
    FILE *file;
    char filename[20] = "fortunes.txt";
    struct fortune fortunes[NUM_FORTUNES];
    int i, j;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    for (i = 0; i < NUM_FORTUNES; i++) {
        fscanf(file, "%s", fortunes[i].text);
        fortunes[i].length = strlen(fortunes[i].text);
    }

    fclose(file);
}

void print_fortune(int index) {
    struct fortune fortunes[NUM_FORTUNES];

    read_fortunes();

    printf("Your fortune: %s\n", fortunes[index].text);
}

int main(void) {
    int choice;

    srand(time(NULL));
    generate_fortunes();

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a fortune\n");
        printf("2. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Your fortune is:\n");
            print_fortune(rand() % NUM_FORTUNES);
            break;
        case 2:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 2);

    return 0;
}