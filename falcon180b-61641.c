//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100
#define MAX_LINES 10

typedef struct {
    char *text;
    int length;
} fortune_t;

fortune_t fortunes[MAX_FORTUNES];

int load_fortunes() {
    FILE *fp;
    char line[MAX_LINES];
    int count = 0;

    fp = fopen("fortunes.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINES, fp)!= NULL) {
        fortunes[count].text = strdup(line);
        fortunes[count].length = strlen(line);
        count++;
    }

    fclose(fp);

    return count;
}

void print_fortune(int index) {
    printf("%s\n", fortunes[index].text);
}

int main() {
    srand(time(NULL));

    int num_fortunes = load_fortunes();

    if (num_fortunes == 0) {
        printf("Error: no fortunes found.\n");
        exit(1);
    }

    int choice;
    char input[MAX_LINES];

    while (1) {
        printf("Enter your choice:\n");
        printf("1. Get a random fortune\n");
        printf("2. Add a new fortune\n");
        printf("3. Quit\n");

        fgets(input, MAX_LINES, stdin);

        if (tolower(input[0]) == 'q') {
            break;
        }

        switch (tolower(input[0])) {
        case '1':
            printf("Your fortune:\n");
            choice = rand() % num_fortunes;
            print_fortune(choice);
            break;
        case '2':
            printf("Enter your new fortune:\n");
            fgets(input, MAX_LINES, stdin);
            fortunes[num_fortunes].text = strdup(input);
            fortunes[num_fortunes].length = strlen(input);
            num_fortunes++;
            printf("Fortune added.\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}