//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 50
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

void generate_fortunes() {
    FILE *file = fopen("fortunes.txt", "w");
    if (file == NULL) {
        printf("Error: Could not create fortunes file.\n");
        exit(1);
    }

    srand(time(NULL));

    for (int i = 0; i < MAX_FORTUNES; i++) {
        Fortune fortune = { 0 };
        int length = rand() % MAX_FORTUNE_LENGTH + 1;
        for (int j = 0; j < length; j++) {
            char c = rand() % 26 + 'a';
            if (j == 0 || j == length - 1) {
                c = toupper(c);
            }
            fortune.text[j] = c;
        }
        fprintf(file, "%s\n", fortune.text);
    }

    fclose(file);
}

int main() {
    generate_fortunes();

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("What is your name? ");
    char name[MAX_FORTUNE_LENGTH];
    scanf("%s", name);

    printf("Greetings, %s! I have a special fortune just for you:\n\n", name);

    FILE *file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open fortunes file.\n");
        exit(1);
    }

    char fortune[MAX_FORTUNE_LENGTH];
    fgets(fortune, MAX_FORTUNE_LENGTH, file);
    fclose(file);

    printf("%s\n", fortune);

    return 0;
}