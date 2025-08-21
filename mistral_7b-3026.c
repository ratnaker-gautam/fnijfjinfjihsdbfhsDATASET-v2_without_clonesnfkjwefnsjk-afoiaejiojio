//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MIN_LENGTH 10
#define MAX_LENGTH 50
#define SHAPES 6

typedef struct {
    char name[20];
    char *shape;
} Shape;

Shape shapes[SHAPES] = {
    {"Triangle", "***"},
    {"Square", "****"},
    {"Pentagon", "*****"},
    {"Hexagon", "******"},
    {"Heptagon", "*******"},
    {"Octagon", "********"}
};

void print_shape(char *shape) {
    printf("\033[1;1H"); // Move the cursor to the home position
    printf("%s\n", shape);
}

void generate_random_string(char *str, int length) {
    for (int i = 0; i < length; i++) {
        str[i] = 'A' + rand() % 26;
    }
    str[length] = '\0';
}

int main() {
    srand(time(NULL));

    int total_time = 0;
    int num_trials = 10;

    for (int i = 0; i < num_trials; i++) {
        int length = rand() % (MAX_LENGTH - MIN_LENGTH + 1) + MIN_LENGTH;
        char str[length];
        generate_random_string(str, length);

        clock_t start = clock();

        for (int j = 0; j < strlen(str); j++) {
            int shape_index = rand() % SHAPES;
            print_shape(shapes[shape_index].shape);
            usleep(100000); // Delay for 100ms to simulate typing speed
            usleep(1000 * (str[j] - 'A' + 1)); // Delay based on character ASCII value
        }

        clock_t end = clock();
        total_time += (end - start);

        printf("Trial %d: Typed '%s' with a time of %fs\n", i + 1, str, (float)(end - start) / CLOCKS_PER_SEC);
    }

    float avg_time_per_trial = (float)total_time / num_trials;
    printf("Average time per trial: %fs\n", avg_time_per_trial);

    return 0;
}