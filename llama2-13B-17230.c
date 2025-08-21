//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define GRATITUDE_COUNT 10

void print_gratitude(const char* message) {
    printf("🙏 %s\n", message);
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    // Gratitude loop
    for (int i = 0; i < GRATITUDE_COUNT; i++) {
        char* gratitude = malloc(100);
        sprintf(gratitude, "I am grateful for %s", i % 2 == 0 ? "life" : "the opportunity to learn");
        print_gratitude(gratitude);
        free(gratitude);
    }

    // Random act of kindness loop
    for (int i = 0; i < 10; i++) {
        int random_act = rand() % 3;
        switch (random_act) {
            case 0:
                printf("🎁 I just paid for the coffee of the person behind me in line! ☕️\n");
                break;
            case 1:
                printf("🌳 I just planted a tree in a park! 🌳🐝\n");
                break;
            case 2:
                printf("🐰 I just donated a book to a local library! 📚🐰\n");
                break;
        }
    }

    // Happiness loop
    for (int i = 0; i < 10; i++) {
        int happiness = rand() % 100;
        switch (happiness) {
            case 0:
                printf("😔 I'm feeling a little down today...\n");
                break;
            case 1:
                printf("😊 I'm feeling happy and content today! 😊\n");
                break;
            case 100:
                printf("😍 I'm feeling overjoyed and grateful today! 😍\n");
                break;
        }
    }

    return 0;
}