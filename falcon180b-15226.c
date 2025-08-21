//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"You will meet a tall, dark stranger. ", 32},
    {"A financial opportunity is coming your way. ", 41},
    {"Beware of a friend who is not what they seem. ", 45},
    {"You will receive good news from afar. ", 30},
    {"Your hard work will soon pay off. ", 34},
    {"A new love interest will enter your life. ", 39},
    {"Do not be afraid to take risks. ", 27},
    {"You will experience a sudden change in fortune. ", 48},
    {"Someone close to you needs your help. ", 40},
    {"Trust your instincts and follow your heart. ", 45}
};

void generate_fortune(Fortune* fortune) {
    int index = rand() % MAX_FORTUNES;
    strcpy(fortune->text, fortunes[index].text);
    fortune->length = fortunes[index].length;
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Automated Fortune Teller!\n\n");

    char input[MAX_FORTUNE_LENGTH];
    printf("Please enter your name: ");
    fgets(input, MAX_FORTUNE_LENGTH, stdin);

    Fortune fortune;
    generate_fortune(&fortune);

    printf("\n%s, your fortune is:\n\n", input);
    for (int i = 0; i < fortune.length; i++) {
        printf("%c", fortune.text[i]);
        usleep(100000); // Pause for a short time to create suspense
    }

    return 0;
}