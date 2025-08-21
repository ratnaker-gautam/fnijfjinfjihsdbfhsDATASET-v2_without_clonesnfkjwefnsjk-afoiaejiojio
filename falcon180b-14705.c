//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: careful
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
    FILE *fp;
    char line[MAX_FORTUNE_LENGTH];
    int i = 0;

    fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_FORTUNE_LENGTH, fp)!= NULL) {
        strcpy(fortunes[i].text, line);
        i++;
    }

    numFortunes = i;

    fclose(fp);
}

void tellFortune() {
    int fortuneIndex;

    srand(time(NULL));
    fortuneIndex = rand() % numFortunes;

    printf("%s\n", fortunes[fortuneIndex].text);
}

int main() {
    loadFortunes();

    while (1) {
        printf("Would you like to hear a fortune? (y/n): ");
        char response;
        scanf("%c", &response);

        if (response == 'y' || response == 'Y') {
            tellFortune();
        } else {
            break;
        }
    }

    return 0;
}