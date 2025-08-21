//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char* text;
    int weight;
} Fortune;

Fortune fortunes[] = {
    {"Your future is uncertain. Be prepared for anything. ", 10},
    {"You will soon encounter a great opportunity. Seize it! ", 20},
    {"A new love interest is on the horizon. Keep your heart open. ", 15},
    {"Beware of false friends. They may lead you astray. ", 5},
    {"Success is within reach. Keep pushing forward. ", 25},
    {"A financial windfall is coming your way. Save wisely. ", 30},
    {"Travel awaits you. Embrace new experiences. ", 20},
    {"Your hard work will pay off soon. Stay focused. ", 15},
    {"Trust your instincts. They will guide you well. ", 10},
    {"A surprise awaits you. Be open to change. ", 5}
};

void print_fortune(Fortune* fortune) {
    printf("%s\n", fortune->text);
}

int main() {
    srand(time(NULL));
    int num_fortunes = 3;

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I will tell you %d fortunes.\n\n", num_fortunes);

    for (int i = 0; i < num_fortunes; i++) {
        int total_weight = 0;
        Fortune* chosen_fortune = NULL;

        for (int j = 0; j < sizeof(fortunes)/sizeof(fortunes[0]); j++) {
            total_weight += fortunes[j].weight;

            if (rand() % total_weight == i) {
                chosen_fortune = &fortunes[j];
                break;
            }
        }

        if (chosen_fortune!= NULL) {
            print_fortune(chosen_fortune);
        } else {
            printf("An error occurred. Please try again.\n");
        }
    }

    return 0;
}