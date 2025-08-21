//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

// structure to hold fortunes
typedef struct {
    char text[80];
} fortune;

// function prototypes
void load_fortunes(fortune fortunes[]);
void print_fortune(fortune f);

int main() {
    srand(time(NULL));
    fortune fortunes[MAX_FORTUNES];
    load_fortunes(fortunes);

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a number between 1 and %d:\n", MAX_FORTUNES);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= MAX_FORTUNES) {
            print_fortune(fortunes[choice - 1]);
        } else {
            printf("Invalid choice. Try again.\n");
        }
    } while (1);

    return 0;
}

// load fortunes from a text file
void load_fortunes(fortune fortunes[]) {
    FILE *fp;
    char line[80];
    int i = 0;

    fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        strcpy(fortunes[i].text, line);
        i++;
    }

    fclose(fp);
}

// print a random fortune
void print_fortune(fortune f) {
    printf("\n%s\n", f.text);
}