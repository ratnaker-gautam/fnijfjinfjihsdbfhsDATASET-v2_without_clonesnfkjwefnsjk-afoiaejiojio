//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNE 100
#define MAX_LENGTH 80

// structure to hold each fortune
typedef struct {
    char text[MAX_LENGTH];
    int length;
} fortune;

// function prototypes
void load_fortunes(fortune *fortunes);
int pick_random_fortune(fortune *fortunes, int num_fortunes);

int main(int argc, char *argv[]) {
    fortune fortunes[MAX_FORTUNE];
    load_fortunes(fortunes);

    int num_fortunes = sizeof(fortunes) / sizeof(fortunes[0]);
    int choice;

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Inspired by Romeo and Juliet.\n");
    printf("How many fortunes would you like to hear? ");
    scanf("%d", &choice);

    if (choice < 1 || choice > num_fortunes) {
        printf("Invalid choice.\n");
        return 1;
    }

    for (int i = 0; i < choice; i++) {
        int index = pick_random_fortune(fortunes, num_fortunes);
        printf("\nFortune #%d:\n%s\n", i+1, fortunes[index].text);
    }

    return 0;
}

// load fortunes from a file
void load_fortunes(fortune *fortunes) {
    FILE *fp;
    char line[MAX_LENGTH];
    int count = 0;

    fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error opening fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LENGTH, fp)!= NULL) {
        if (count >= MAX_FORTUNE) {
            printf("Too many fortunes in file.\n");
            exit(1);
        }
        strcpy(fortunes[count].text, line);
        fortunes[count].length = strlen(line);
        count++;
    }

    fclose(fp);
}

// pick a random fortune from the array
int pick_random_fortune(fortune *fortunes, int num_fortunes) {
    return rand() % num_fortunes;
}