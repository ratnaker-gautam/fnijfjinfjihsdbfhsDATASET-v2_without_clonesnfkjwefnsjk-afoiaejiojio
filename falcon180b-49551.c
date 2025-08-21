//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int numFortunes;

void loadFortunes() {
    FILE *file;
    char line[MAX_FORTUNE_LENGTH];
    int i = 0;

    if ((file = fopen("fortunes.txt", "r")) == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_FORTUNE_LENGTH, file)!= NULL && i < MAX_FORTUNES) {
        strcpy(fortunes[i].text, line);
        i++;
    }

    numFortunes = i;

    fclose(file);
}

int main() {
    int choice;

    srand(time(NULL));

    loadFortunes();

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int index = rand() % numFortunes;
            printf("%s\n", fortunes[index].text);
        }

    } while (choice!= 2);

    return 0;
}