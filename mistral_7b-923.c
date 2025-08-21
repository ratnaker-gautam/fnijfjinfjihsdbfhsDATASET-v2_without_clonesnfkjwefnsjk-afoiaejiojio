//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

// Structure to store fortune
typedef struct {
    char* fortune;
    int happinessLevel;
} Fortune;

// Function to generate random number
int randomNumberGenerator(int limit) {
    return rand() % limit;
}

// Function to display fortune
void displayFortune(Fortune fortune) {
    printf("\nYour fortune for today:\n");
    printf("%s\n", fortune.fortune);
    printf("Your happiness level today is: %d\n", fortune.happinessLevel);
}

// Function to generate fortune
Fortune generateFortune() {
    int happinessLevel = randomNumberGenerator(10) + 1;

    Fortune fortune;

    switch (randomNumberGenerator(MAX_FORTUNES)) {
        case 0:
            fortune.fortune = "Today is a day filled with joy and laughter!";
            fortune.happinessLevel = happinessLevel;
            break;
        case 1:
            fortune.fortune = "A secret door will open for you today!";
            fortune.happinessLevel = happinessLevel;
            break;
        case 2:
            fortune.fortune = "You will find a hidden treasure today!";
            fortune.happinessLevel = happinessLevel;
            break;
        case 3:
            fortune.fortune = "Your hard work will pay off today!";
            fortune.happinessLevel = happinessLevel;
            break;
        case 4:
            fortune.fortune = "A kind gesture from you will be rewarded today!";
            fortune.happinessLevel = happinessLevel;
            break;
        case 5:
            fortune.fortune = "Good things come in small packages!";
            fortune.happinessLevel = happinessLevel;
            break;
        case 6:
            fortune.fortune = "You will make a new friend today!";
            fortune.happinessLevel = happinessLevel;
            break;
        case 7:
            fortune.fortune = "The stars are aligned in your favor today!";
            fortune.happinessLevel = happinessLevel;
            break;
        case 8:
            fortune.fortune = "Your dreams will come true today!";
            fortune.happinessLevel = happinessLevel;
            break;
        case 9:
            fortune.fortune = "A surprise awaits you today!";
            fortune.happinessLevel = happinessLevel;
            break;
    }

    return fortune;
}

int main() {
    srand(time(NULL));

    Fortune fortune = generateFortune();
    displayFortune(fortune);

    return 0;
}