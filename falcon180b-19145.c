//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

// Fortune structure
typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

// Function prototypes
void generateFortunes(Fortune fortunes[]);
void printFortune(const Fortune *fortune);

int main(void) {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize fortunes array
    Fortune fortunes[MAX_FORTUNES];
    generateFortunes(fortunes);

    // Print a random fortune
    int index = rand() % MAX_FORTUNES;
    printFortune(&fortunes[index]);

    return 0;
}

void generateFortunes(Fortune fortunes[]) {
    // Initialize fortunes with default values
    for (int i = 0; i < MAX_FORTUNES; i++) {
        strcpy(fortunes[i].text, "Your future is uncertain. ");
    }

    // Overwrite some fortunes with custom values
    fortunes[0].text[0] = '\0';
    strcat(fortunes[0].text, "You will meet a tall, dark stranger. ");
    fortunes[1].text[0] = '\0';
    strcat(fortunes[1].text, "A financial windfall is in your future. ");
    fortunes[2].text[0] = '\0';
    strcat(fortunes[2].text, "Beware of false friends and flatterers. ");
}

void printFortune(const Fortune *fortune) {
    printf("Your fortune: %s\n", fortune->text);
}