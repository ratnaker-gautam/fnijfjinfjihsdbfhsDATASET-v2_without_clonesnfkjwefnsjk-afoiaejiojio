//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100

struct fortune {
    char text[80];
    int length;
};

void load_fortunes(struct fortune fortunes[]) {
    FILE *fp;
    char line[80];
    int i = 0;

    fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error loading fortunes.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        fortunes[i].length = strlen(line);
        strcpy(fortunes[i].text, line);
        i++;
    }

    fclose(fp);
}

void print_fortune(struct fortune fortune) {
    int i;

    for (i = 0; i < fortune.length; i++) {
        printf("%c", toupper(fortune.text[i]));
        if (i % 80 == 0) {
            printf("\n");
        }
    }
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    int num_fortunes, choice;

    srand(time(NULL));
    num_fortunes = rand() % MAX_FORTUNES + 1;

    load_fortunes(fortunes);

    printf("Welcome to the Automated Fortune Teller!\n\n");

    while (1) {
        printf("Enter your choice:\n");
        printf("1. Get a fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int index = rand() % num_fortunes;
            print_fortune(fortunes[index]);
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}