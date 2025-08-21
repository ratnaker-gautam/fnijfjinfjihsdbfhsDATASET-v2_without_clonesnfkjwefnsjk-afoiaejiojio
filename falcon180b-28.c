//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/timeb.h>

#define MAX_ELEMENTS 118
#define MAX_ATOMS 500
#define MAX_INPUT 80

typedef struct {
    char symbol[MAX_INPUT];
    char name[MAX_INPUT];
    int atomic_number;
    int atomic_mass;
    int group;
    int period;
    int block;
    char category[MAX_INPUT];
} Element;

Element elements[MAX_ELEMENTS];

void load_elements() {
    FILE *fp = fopen("elements.txt", "r");
    if (fp == NULL) {
        printf("Error loading elements.txt\n");
        exit(1);
    }
    int i = 0;
    while (fscanf(fp, "%s%s%d%d%d%d%d%s", elements[i].symbol, elements[i].name, &elements[i].atomic_number, &elements[i].atomic_mass, &elements[i].group, &elements[i].period, &elements[i].block, elements[i].category)!= EOF) {
        i++;
    }
    fclose(fp);
}

int main() {
    srand(time(NULL));
    load_elements();
    int num_questions = rand() % 10 + 1;
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n", num_questions);
    int score = 0;
    for (int i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        Element *e = &elements[index];
        char question[MAX_INPUT];
        sprintf(question, "What is the symbol for %s? ", e->name);
        char answer[MAX_INPUT];
        strcpy(answer, e->symbol);
        tolower(answer);
        char input[MAX_INPUT];
        printf("%s\n", question);
        fgets(input, MAX_INPUT, stdin);
        trim(input);
        tolower(input);
        if (strcmp(input, answer) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", answer);
        }
    }
    printf("You scored %d out of %d.\n", score, num_questions);
    return 0;
}

void trim(char *str) {
    int len = strlen(str);
    while (len > 0 && str[len - 1] == '\n') {
        str[--len] = '\0';
    }
}