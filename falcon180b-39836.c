//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LEN 80
#define MAX_LINES 10

typedef struct {
    char *text;
    int len;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int numFortunes = 0;

void addFortune(char *text) {
    if (numFortunes >= MAX_FORTUNES) {
        printf("Error: Too many fortunes.\n");
        exit(1);
    }
    fortunes[numFortunes].text = strdup(text);
    fortunes[numFortunes].len = strlen(text);
    numFortunes++;
}

void initFortunes() {
    addFortune("You will meet someone special today. ");
    addFortune("A surprise awaits you in the near future. ");
    addFortune("Your hard work will pay off soon. ");
    addFortune("A new opportunity will present itself to you. ");
    addFortune("You will receive unexpected news. ");
    addFortune("Your luck will change for the better. ");
    addFortune("You will find success in your endeavors. ");
    addFortune("A friend will offer you help when you need it. ");
    addFortune("You will overcome a challenge. ");
    addFortune("You will experience a moment of pure joy. ");
}

void printFortune(Fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    srand(time(NULL));
    initFortunes();

    int numLines = rand() % MAX_LINES + 1;
    char *lines[MAX_LINES];

    for (int i = 0; i < numLines; i++) {
        int len = rand() % MAX_FORTUNE_LEN + 1;
        lines[i] = malloc(len + 1);
        strncpy(lines[i], fortunes[rand() % numFortunes].text, len);
        lines[i][len] = '\0';
    }

    for (int i = 0; i < numLines; i++) {
        printf("%s\n", lines[i]);
    }

    for (int i = 0; i < numLines; i++) {
        free(lines[i]);
    }

    return 0;
}