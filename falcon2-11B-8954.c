//Falcon2-11B DATASET v1.0 Category: Browser Plugin ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_sentence() {
    srand(time(NULL));
    int i;
    char sentence[100];
    for (i = 0; i < 100; i++) {
        sentence[i] = 'a' + rand() % 26;
    }
    sentence[i] = '\0';
    printf("%s\n", sentence);
}

void print_input() {
    char input[100];
    printf("Enter some text: ");
    fgets(input, 100, stdin);
    printf("You entered: %s\n", input);
}

void print_random_number() {
    int i;
    srand(time(NULL));
    int number = rand() % 100 + 1;
    printf("The random number is: %d\n", number);
}

int main() {
    char mode = '1';
    int choice;

    while (1) {
        switch (mode) {
            case '1':
                print_sentence();
                mode = '2';
                break;
            case '2':
                print_input();
                mode = '3';
                break;
            case '3':
                print_random_number();
                mode = '1';
                break;
            default:
                printf("Invalid mode\n");
                break;
        }

        printf("Enter mode: 1 (sentence), 2 (input), 3 (random number), or any other key to exit: ");
        fgets(mode, 1, stdin);
    }

    return 0;
}