//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: visionary
// Visionary Arithmetic in a Dreamlike State

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define DREAM_LEN 100
#define DREAM_NUMBER 10

typedef struct dream {
    int num;
    char name[DREAM_LEN];
} dream_t;

dream_t dreams[DREAM_NUMBER];

void init_dreams() {
    int i;
    for (i = 0; i < DREAM_NUMBER; i++) {
        dreams[i].num = rand() % 10;
        sprintf(dreams[i].name, "Dream %d: %d", i + 1, dreams[i].num);
    }
}

void print_dreams() {
    int i;
    for (i = 0; i < DREAM_NUMBER; i++) {
        printf("%d. %s\n", dreams[i].num, dreams[i].name);
    }
}

void add_dream(int num) {
    int i;
    for (i = 0; i < DREAM_NUMBER; i++) {
        if (dreams[i].num + num < 10) {
            dreams[i].num += num;
            break;
        }
    }
    if (i == DREAM_NUMBER) {
        printf("Dream overflow! Total: %d\n", dreams[i].num);
    }
}

int main() {
    srand(time(NULL));
    init_dreams();

    while (1) {
        int choice;
        printf("Enter choice (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_dream(1);
                break;
            case 2:
                add_dream(-1);
                break;
            case 3:
                add_dream(rand() % 2);
                break;
            case 4:
                print_dreams();
                break;
            case 5:
                exit(0);
                break;
            default:
                printf("Invalid choice\n");
                break;
        }
    }

    return 0;
}