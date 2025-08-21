//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRATITUDE_STRING "Thank you for using my program!"

int main() {
    int num_of_days = 30; // 30 days of gratitude
    int i;

    // Generate a random act of kindness for each day
    for (i = 0; i < num_of_days; i++) {
        int random_act = rand() % 10;
        switch (random_act) {
            case 0:
                printf("Here's a virtual hug for you today! 🤗\n");
                break;
            case 1:
                printf("I'll give you a virtual high-five today! 👋\n");
                break;
            case 2:
                printf("You get a virtual cookie today! 🍪\n");
                break;
            case 3:
                printf("I'll sing you a virtual song today! 🎶\n");
                break;
            case 4:
                printf("You're getting a virtual bear hug today! 🐻\n");
                break;
            case 5:
                printf("I'll make you a virtual cup of tea today! 🍵\n");
                break;
            case 6:
                printf("You're getting a virtual penguin today! 🐧\n");
                break;
            case 7:
                printf("I'll give you a virtual pat on the back today! 👊\n");
                break;
            case 8:
                printf("You're getting a virtual snowflake today! ❄️\n");
                break;
            case 9:
                printf("I'll make you a virtual smiley face today! 😊\n");
                break;
        }
    }

    // Display the gratitude string at the end
    printf(GRATITUDE_STRING "\n");

    return 0;
}