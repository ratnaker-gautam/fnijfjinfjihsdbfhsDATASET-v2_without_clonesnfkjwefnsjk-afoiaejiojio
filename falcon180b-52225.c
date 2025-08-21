//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

typedef struct {
    char *text;
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"The future is yours to shape. ", 28},
    {"You will find success in unexpected places. ", 44},
    {"A new opportunity is coming your way. ", 32},
    {"Your hard work will pay off soon. ", 35},
    {"A pleasant surprise awaits you. ", 31},
    {"You are destined for greatness. ", 33},
    {"The stars align in your favor. ", 30},
    {"A wise decision will lead to prosperity. ", 42},
    {"Your dreams are within reach. ", 28},
    {"A journey awaits you. ", 21}
};

void shuffle(Fortune *fortunes, int n) {
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        Fortune temp = fortunes[i];
        fortunes[i] = fortunes[j];
        fortunes[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    shuffle(fortunes, MAX_FORTUNES);

    char input[100];
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please type your name: ");
    scanf("%s", input);

    printf("\n%s, your fortune is:\n", input);
    for (int i = 0; i < MAX_FORTUNES; i++) {
        if (fortunes[i].length > strlen(input)) {
            printf("%s\n", fortunes[i].text);
            break;
        }
    }

    return 0;
}