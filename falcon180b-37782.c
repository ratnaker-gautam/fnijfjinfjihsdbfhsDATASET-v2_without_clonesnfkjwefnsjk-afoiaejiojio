//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_LENGTH 80

typedef struct {
    char text[MAX_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"You will meet a tall, dark stranger.", 32},
    {"A great opportunity is coming your way.", 38},
    {"Beware of false friends and flatterers.", 45},
    {"You will soon receive good news from afar.", 48},
    {"A pleasant surprise awaits you today.", 35},
    {"Your hard work will pay off in the end.", 42},
    {"Do not let fear hold you back from your dreams.", 60},
    {"A new friendship will blossom in the coming days.", 50},
    {"You will find success in an unexpected place.", 40},
    {"Trust your instincts and follow your heart.", 45}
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

    if (choice >= 1 && choice <= MAX_FORTUNES) {
        printf("Your fortune is:\n%s\n", fortunes[choice - 1].text);
    } else {
        printf("Invalid choice. Please try again.\n");
    }

    return 0;
}