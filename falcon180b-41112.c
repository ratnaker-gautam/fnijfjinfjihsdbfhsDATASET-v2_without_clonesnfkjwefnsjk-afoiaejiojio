//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes;

void read_fortunes(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", filename);
        exit(1);
    }

    char line[MAX_FORTUNE_LENGTH];
    while (fgets(line, MAX_FORTUNE_LENGTH, file)!= NULL) {
        strcpy(fortunes[num_fortunes].text, line);
        num_fortunes++;
    }

    fclose(file);
}

void generate_random_number(int* result, int min, int max) {
    *result = rand() % (max - min + 1) + min;
}

int main() {
    srand(time(NULL));

    read_fortunes("fortunes.txt");

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Enter your choice:\n");
        printf("1. Get a random fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int index;
            generate_random_number(&index, 0, num_fortunes - 1);
            printf("%s\n", fortunes[index].text);
            break;

        case 2:
            printf("Goodbye!\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 2);

    return 0;
}