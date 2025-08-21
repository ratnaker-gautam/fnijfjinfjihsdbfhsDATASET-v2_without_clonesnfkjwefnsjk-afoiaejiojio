//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"You will have good luck today. ", 31},
    {"A new opportunity will come your way. ", 41},
    {"You will meet someone special soon. ", 27},
    {"Success is within your reach. ", 28},
    {"Your hard work will pay off. ", 30},
    {"You will receive a surprise gift. ", 34},
    {"A friend will need your help. ", 33},
    {"You will overcome a challenge. ", 35},
    {"Your dreams will come true. ", 29},
    {"You will find happiness in unexpected places. ", 42}
};

void shuffle(Fortune* array, int n) {
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        Fortune temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    shuffle(fortunes, MAX_FORTUNES);

    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please choose a number between 1 and %d:\n", MAX_FORTUNES);
    scanf("%d", &choice);

    if (choice < 1 || choice > MAX_FORTUNES) {
        printf("Invalid choice. Goodbye.\n");
        return 1;
    }

    Fortune fortune = fortunes[choice - 1];
    printf("Your fortune is:\n%s\n", fortune.text);

    return 0;
}