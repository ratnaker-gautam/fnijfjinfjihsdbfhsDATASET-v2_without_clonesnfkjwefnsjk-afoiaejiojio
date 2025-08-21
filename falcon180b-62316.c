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
int numFortunes;

void generateFortunes() {
    FILE *file;
    char line[MAX_FORTUNE_LENGTH];
    int i = 0;

    file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error: cannot open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_FORTUNE_LENGTH, file)!= NULL) {
        strcpy(fortunes[i].text, line);
        i++;
    }

    numFortunes = i;
    fclose(file);
}

void printFortune(int index) {
    printf("%s\n", fortunes[index].text);
}

int main() {
    srand(time(NULL));

    generateFortunes();

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Enter 1 to get a random fortune or 0 to quit:\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int index = rand() % numFortunes;
            printFortune(index);
        }
    } while (choice == 1);

    return 0;
}