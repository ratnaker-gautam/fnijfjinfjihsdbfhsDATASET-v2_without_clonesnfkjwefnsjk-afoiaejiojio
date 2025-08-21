//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
};

void generate_fortunes(struct fortune fortunes[MAX_FORTUNES]) {
    const char *const fortunes_data[] = {
        "You will have a successful day.",
        "A new opportunity will come your way.",
        "You will receive good news soon.",
        "Your hard work will pay off.",
        "You are destined for greatness.",
        "A pleasant surprise awaits you.",
        "You will meet someone special today.",
        "Your dreams will come true.",
        "You will find happiness in unexpected places.",
        "You are loved and appreciated."
    };

    for (int i = 0; i < MAX_FORTUNES; ++i) {
        strncpy(fortunes[i].text, fortunes_data[i % 10], MAX_FORTUNE_LENGTH);
    }
}

int main() {
    srand(time(NULL));

    struct fortune fortunes[MAX_FORTUNES];
    generate_fortunes(fortunes);

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            {
                int fortune_index = rand() % MAX_FORTUNES;
                printf("Your fortune is: %s\n", fortunes[fortune_index].text);
            }
            break;

        case 2:
            printf("Goodbye!\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 2);

    return 0;
}