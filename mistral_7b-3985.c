//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINES 100
#define BUFFER_SIZE 256

struct Memory {
    char data[BUFFER_SIZE];
    int line_number;
};

struct Memory memories[MAX_LINES];

int main() {
    int current_line = 0;
    int user_input;

    srand(time(NULL));

    for (int i = 0; i < MAX_LINES; i++) {
        memories[i].line_number = i + 1;
        memset(memories[i].data, '\0', BUFFER_SIZE);
    }

    while (1) {
        printf("\n%s\n", memories[current_line].data);
        fflush(stdout);

        printf("\nDo you want to travel back in time? (1 for Yes, 0 for No)\n");
        scanf("%d", &user_input);

        if (user_input == 1) {
            if (current_line > 0) {
                current_line--;
                continue;
            }
        }

        int random_line = rand() % MAX_LINES;

        while (memories[random_line].line_number == current_line) {
            random_line = rand() % MAX_LINES;
        }

        current_line = random_line;
        strcpy(memories[current_line].data, "A romantic sunset with you, my love...");
    }

    return 0;
}