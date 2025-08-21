//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 80
#define MAX_NUM_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

Fortune fortunes[MAX_NUM_FORTUNES];
int numFortunes;

void initFortunes() {
    FILE *f;
    char line[MAX_LINE_LENGTH];
    int i = 0;

    f = fopen("fortunes.txt", "r");
    if (f == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, f)!= NULL && i < MAX_NUM_FORTUNES) {
        strcpy(fortunes[i].text, line);
        i++;
    }

    numFortunes = i;
    fclose(f);
}

void generateFortune() {
    int len;
    char *p;

    srand(time(NULL));
    len = rand() % MAX_FORTUNE_LENGTH + 1;
    p = fortunes[rand() % numFortunes].text;

    while (isspace(*p)) {
        p++;
    }

    strncpy(fortunes[numFortunes].text, p, len);
    fortunes[numFortunes].text[len] = '\0';
    numFortunes++;
}

void tellFortune() {
    printf("Your fortune is:\n%s\n", fortunes[numFortunes - 1].text);
}

int main() {
    initFortunes();

    while (1) {
        system("clear");
        printf("Welcome to the Automated Fortune Teller!\n\n");
        tellFortune();

        printf("Would you like to generate another fortune? (y/n): ");
        char choice;
        scanf(" %c", &choice);

        if (tolower(choice) == 'n') {
            break;
        }

        generateFortune();
    }

    return 0;
}