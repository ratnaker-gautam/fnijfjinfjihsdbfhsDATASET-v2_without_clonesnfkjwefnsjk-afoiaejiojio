//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char fortune[MAX_FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int numFortunes;

void generateFortunes() {
    char fortunesFile[100] = "fortunes.txt";
    FILE *file;
    char line[MAX_FORTUNE_LENGTH];
    int i = 0;

    file = fopen(fortunesFile, "r");
    if (file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_FORTUNE_LENGTH, file)!= NULL) {
        strcpy(fortunes[i].fortune, line);
        i++;
        if (i >= MAX_FORTUNES) {
            break;
        }
    }

    numFortunes = i;
    fclose(file);
}

char* getRandomFortune() {
    int randIndex;

    if (numFortunes == 0) {
        generateFortunes();
    }

    randIndex = rand() % numFortunes;

    return fortunes[randIndex].fortune;
}

void tellFortune() {
    char* fortune = getRandomFortune();
    printf("%s\n", fortune);
}

int main() {
    srand(time(NULL));
    tellFortune();
    return 0;
}