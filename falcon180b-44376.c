//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FORTUNE_COUNT 100
#define FORTUNE_LENGTH 80

struct fortune {
    char text[FORTUNE_LENGTH];
};

void init_fortunes(struct fortune fortunes[]) {
    int i;
    for(i = 0; i < FORTUNE_COUNT; i++) {
        fortunes[i].text[0] = '\0';
    }
}

void add_fortune(struct fortune fortunes[], char* fortune_text) {
    int i;
    for(i = 0; i < FORTUNE_COUNT; i++) {
        if(fortunes[i].text[0] == '\0') {
            strncpy(fortunes[i].text, fortune_text, FORTUNE_LENGTH);
            fortunes[i].text[FORTUNE_LENGTH-1] = '\0';
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    struct fortune fortunes[FORTUNE_COUNT];
    init_fortunes(fortunes);
    add_fortune(fortunes, "You will meet a tall, dark stranger.");
    add_fortune(fortunes, "A great adventure awaits you!");
    add_fortune(fortunes, "You will find true love within the week.");
    add_fortune(fortunes, "Beware of falling pianos!");
    add_fortune(fortunes, "A financial windfall is coming your way.");
    add_fortune(fortunes, "You will travel to exotic lands.");
    add_fortune(fortunes, "A long-lost relative will contact you.");
    add_fortune(fortunes, "You will win the lottery!");
    add_fortune(fortunes, "Your lucky numbers are 4, 8, 15, 16, 23, and 42.");
    add_fortune(fortunes, "A new job opportunity will present itself.");
    add_fortune(fortunes, "You will discover a hidden talent.");
    add_fortune(fortunes, "Beware of cats wearing hats!");
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I will now tell your fortune...\n");
    int fortune_index = rand() % FORTUNE_COUNT;
    printf("%s\n", fortunes[fortune_index].text);
    return 0;
}