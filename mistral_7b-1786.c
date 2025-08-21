//MISTRAL-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>

#define ROWS 19
#define COLS 21

typedef struct {
    char symbol[3];
    char name[20];
    int group;
} Element;

Element elements[ROWS][COLS];

void printTable() {
    printf("______________________________________________________________\n");
    for (int i = 0; i < ROWS; i++) {
        printf("| %2d |", i + 1);
        for (int j = 0; j < COLS; j++) {
            if (j == 0)
                printf("|---|");
            else if (j == COLS - 1)
                printf("| %-11s | %-15s | %2d |", elements[i][j].symbol, elements[i][j].name, elements[i][j].group);
            else
                printf("|   |");
        }
        printf("|\n");
    }
    printf("______________________________________________________________\n");
}

void initElements() {
    strcpy(elements[0][0].symbol, "H");
    strcpy(elements[0][0].name, "Hydrogen");
    elements[0][0].group = 1;

    strcpy(elements[0][1].symbol, "He");
    strcpy(elements[0][1].name, "Helium");
    elements[0][1].group = 18;

    // Fill the rest of the table here...
}

void quiz() {
    int score = 0;
    char answer[10];

    printf("\nQuiz Time!\n");

    for (int i = 0; i < 10; i++) {
        int question = rand() % (ROWS * COLS);
        int row = question / COLS;
        int col = question % COLS;

        printf("\nQuestion %d:\nWhat is the symbol for the element '%s'?\n", i + 1, elements[row][col].name);
        scanf("%s", answer);

        if (strcmp(answer, elements[row][col].symbol) == 0) {
            score++;
            printf("Correct!\n");
        } else {
            printf("Sorry, that's incorrect. The correct answer is '%s'.\n", elements[row][col].symbol);
        }
    }

    printf("\nQuiz completed. Your score is %d out of 10.\n", score);
}

int main() {
    srand(time(NULL));

    initElements();
    printTable();
    quiz();

    return 0;
}