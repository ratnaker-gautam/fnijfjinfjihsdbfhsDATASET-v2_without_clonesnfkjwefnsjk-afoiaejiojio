//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} fortune;

void generate_fortunes(fortune fortunes[], int num_fortunes) {
    FILE *file;
    char line[MAX_FORTUNE_LENGTH];
    int i = 0;

    file = fopen("fortunes.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open fortunes.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_FORTUNE_LENGTH, file)!= NULL && i < num_fortunes) {
        strcpy(fortunes[i].text, line);
        i++;
    }

    fclose(file);
}

void print_fortune(fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    srand(time(NULL));

    fortune fortunes[MAX_FORTUNES];
    int num_fortunes = 0;

    generate_fortunes(fortunes, MAX_FORTUNES);

    printf("Welcome to the Automated Fortune Teller!\n\n");

    while (1) {
        printf("Please enter your name: ");
        scanf("%s", fortunes[0].text);

        printf("Greetings, %s! I am the Automated Fortune Teller.\n", fortunes[0].text);
        printf("I will now tell you your fortune.\n\n");

        for (int i = 1; i < num_fortunes; i++) {
            printf("%s\n", fortunes[i].text);
        }

        printf("\nThank you for using the Automated Fortune Teller!\n");
        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}