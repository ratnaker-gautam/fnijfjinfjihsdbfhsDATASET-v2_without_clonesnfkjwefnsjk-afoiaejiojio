//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: romantic
#include <stdio.h>
#include <string.h>

#define MAX_QUESTIONS 5

typedef struct {
    char name[20];
    char symbol[3];
    char romanticFact[100];
} Element;

void displayRomanticFact(const char *elementName, const char *fact) {
    printf("Ah, beloved! Here is a charming fact about %s: %s\n\n", elementName, fact);
}

void askQuestion(Element element, int questionNum) {
    char answer[3];

    printf("Question %d: What is the symbol for the element %s? ", questionNum, element.name);
    scanf("%2s", answer);

    if (strcmp(answer, element.symbol) == 0) {
        printf("Oh my heart, you are correct! The symbol for %s is indeed %s.\n", element.name, element.symbol);
        displayRomanticFact(element.name, element.romanticFact);
    } else {
        printf("Alas, dear! That answer breaks my heart. The correct symbol is %s.\n", element.symbol);
        displayRomanticFact(element.name, element.romanticFact);
    }
}

int main() {
    Element periodicTable[MAX_QUESTIONS] = {
        {"Hydrogen", "H", "The lightness of hydrogen lifts even the heaviest spirits."},
        {"Oxygen", "O", "Oxygen is the breath of life, can you feel the love in the air?"},
        {"Carbon", "C", "Carbon is the essence of life, as it holds together all the beauty in the world."},
        {"Gold", "Au", "Gold shines like the promise of love, pure and treasured."},
        {"Silver", "Ag", "Silver beams like the moonlight on a cool, romantic night."}
    };

    printf("Welcome to the Elemental Love Quiz!\n");
    printf("Let us test your knowledge of the periodic table in this dance of chemistry and romance.\n\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        askQuestion(periodicTable[i], i + 1);
    }

    printf("Thank you for indulging in this dance of discovery! May your knowledge sparkle like the stars!\n");

    return 0;
}