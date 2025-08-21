//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define FORTUNE_LENGTH 80

// Struct for fortune cookie message
typedef struct {
    char fortune[FORTUNE_LENGTH];
} FortuneCookie;

// Function to generate random number
int randomNumberGenerator(int limit) {
    srand(time(NULL));
    int randomNumber = rand() % limit;
    return randomNumber;
}

// Function to print fortune cookie message
void printFortuneCookie(FortuneCookie fortune) {
    printf("\n===============================================\n");
    printf("|                                             |\n");
    printf("|      Welcome to the Enchanted Fortune Teller!  |\n");
    printf("|                                             |\n");
    printf("===============================================\n");
    printf("|            Your fortune awaits you...         |\n");
    printf("===============================================\n");
    printf("|                                             |\n");
    printf("|                %s                          |\n", fortune.fortune);
    printf("|                                             |\n");
    printf("===============================================\n");
}

// Function to read fortune cookies from file
FortuneCookie readFortuneCookieFromFile(FILE *file) {
    FortuneCookie fortune;
    fgets(fortune.fortune, FORTUNE_LENGTH, file);
    return fortune;
}

// Function to load fortunes from file
void loadFortunes(FILE *fortuneFile, FortuneCookie fortuneList[MAX_FORTUNES]) {
    for (int i = 0; i < MAX_FORTUNES; i++) {
        fortuneList[i] = readFortuneCookieFromFile(fortuneFile);
    }
}

// Function to choose a random fortune from the list
FortuneCookie chooseRandomFortune(FortuneCookie fortuneList[MAX_FORTUNES]) {
    int randomIndex = randomNumberGenerator(MAX_FORTUNES);
    return fortuneList[randomIndex];
}

int main() {
    FILE *fortuneFile = fopen("fortune.txt", "r");
    if (fortuneFile == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    FortuneCookie fortuneList[MAX_FORTUNES];
    loadFortunes(fortuneFile, fortuneList);
    fclose(fortuneFile);

    FortuneCookie randomFortune = chooseRandomFortune(fortuneList);
    printFortuneCookie(randomFortune);

    return 0;
}