//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num_elements;
    int num_questions;
    int score;
    int i;
    int j;
    int k;
    int correct_answers;
    int user_answer;
    int element_number;
    char element_name[3];
    char *element_symbol;
    struct tm *t;
    char buffer[80];
    FILE *fp;
    char line[80];

    // Initialize random seed
    srand(time(NULL));

    // Open file containing list of elements
    fp = fopen("elements.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open elements file.\n");
        exit(1);
    }

    // Count number of elements in file
    num_elements = 0;
    while (fgets(line, 80, fp)!= NULL) {
        num_elements++;
    }
    rewind(fp);

    // Get number of questions from user
    printf("How many questions do you want to answer? ");
    scanf("%d", &num_questions);

    // Generate random questions
    for (i = 0; i < num_questions; i++) {
        do {
            j = rand() % num_elements;
        } while (j == i); // Ensure element is not already used as answer
        k = rand() % num_elements;
        while (k == j) {
            k = rand() % num_elements;
        }
        element_number = j;
        strcpy(element_name, "");
        strcpy(element_symbol, "");
        fseek(fp, (long)j * sizeof(char), SEEK_SET);
        fgets(line, 80, fp);
        sscanf(line, "%s %s", element_name, element_symbol);
        printf("Question %d:\n", i + 1);
        printf("What is the symbol for %s?\n", element_name);
        printf("A) %s\n", element_symbol);
        printf("B) %s\n", element_symbol);
        printf("C) %s\n", element_symbol);
        printf("D) %s\n", element_symbol);
        scanf("%d", &user_answer);
        if (user_answer == k) {
            correct_answers++;
        }
    }

    // Print score
    score = (int)((float)correct_answers / num_questions * 100);
    printf("\nYou got %d out of %d questions correct (%d%%).\n", correct_answers, num_questions, score);

    return 0;
}