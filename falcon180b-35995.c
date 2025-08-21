//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

// Function to initialize the fortunes array with random fortunes
void initFortunes(char fortunes[MAX_FORTUNES][100]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL && i < MAX_FORTUNES) {
        strcpy(fortunes[i], line);
        i++;
    }

    fclose(fp);
}

// Function to print a random fortune from the fortunes array
void printFortune(char fortunes[MAX_FORTUNES][100]) {
    int index;

    srand(time(NULL));
    index = rand() % MAX_FORTUNES;

    printf("%s\n", fortunes[index]);
}

int main() {
    char fortunes[MAX_FORTUNES][100];

    initFortunes(fortunes);

    while (1) {
        printFortune(fortunes);

        printf("Press enter to get another fortune or type 'quit' to exit.\n");
        scanf("%s", fortunes[0]);

        if (strcmp(fortunes[0], "quit") == 0) {
            break;
        }
    }

    return 0;
}