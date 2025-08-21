//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_FORTUNES 500
#define MAX_LENGTH 100

typedef struct {
    char text[MAX_LENGTH];
    bool used;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int numFortunes;

void initFortunes() {
    FILE *file;
    char line[MAX_LENGTH];
    int i = 0;

    file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LENGTH, file)!= NULL) {
        if (i >= MAX_FORTUNES) {
            printf("Warning: too many fortunes in file.\n");
            break;
        }
        strcpy(fortunes[i].text, line);
        fortunes[i].used = false;
        i++;
    }

    numFortunes = i;
    fclose(file);
}

void askQuestion() {
    char question[MAX_LENGTH];

    printf("Ask me a question: ");
    fgets(question, MAX_LENGTH, stdin);
    question[strcspn(question, "\n")] = '\0';
}

void tellFortune() {
    int index;
    bool found = false;

    srand(time(NULL));
    index = rand() % numFortunes;

    while (!found && index < numFortunes) {
        if (!fortunes[index].used) {
            printf("%s\n", fortunes[index].text);
            fortunes[index].used = true;
            found = true;
        } else {
            index++;
        }
    }

    if (!found) {
        printf("Sorry, no fortunes left.\n");
    }
}

int main() {
    initFortunes();

    while (true) {
        askQuestion();
        tellFortune();
    }

    return 0;
}