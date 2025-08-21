//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_INPUT 100
#define MAX_NUMBER 100000
#define MAGIC_NUMBER 42

struct genius {
    int iq;
    char name[20];
};

struct genius *geniuses[10];

void add_genius(struct genius *g) {
    int i;
    for (i = 0; i < 10; i++) {
        if (geniuses[i] == NULL) {
            geniuses[i] = g;
            break;
        }
    }
}

void print_geniuses() {
    int i;
    for (i = 0; i < 10; i++) {
        if (geniuses[i] != NULL) {
            printf("%d. %s %s\n", i + 1, geniuses[i]->name, geniuses[i]->name);
        }
    }
}

int main() {
    struct genius g1, g2, g3;
    int num1, num2, sum;

    // Initialize the first genius
    g1.iq = 100;
    strcpy(g1.name, "Einstein");

    // Add the first genius to the list
    add_genius(&g1);

    // Initialize the second genius
    g2.iq = 200;
    strcpy(g2.name, "Tesla");

    // Add the second genius to the list
    add_genius(&g2);

    // Initialize the third genius
    g3.iq = 300;
    strcpy(g3.name, "Hawking");

    // Add the third genius to the list
    add_genius(&g3);

    // Calculate the sum of the three geniuses' IQs
    sum = g1.iq + g2.iq + g3.iq;

    // Print the sum
    printf("The sum of the three geniuses' IQs is: %d\n", sum);

    // Print the list of geniuses
    print_geniuses();

    return 0;
}