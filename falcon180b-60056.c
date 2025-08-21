//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ELEMENTS 118

// Structure for each element
typedef struct {
    char symbol[3];
    char name[20];
    int atomic_number;
    float atomic_weight;
} Element;

// Function to print the periodic table
void print_periodic_table(Element elements[], int num_elements) {
    int i;
    for (i = 0; i < num_elements; i++) {
        printf("%-3s %-20s %d %f\n", elements[i].symbol, elements[i].name, elements[i].atomic_number, elements[i].atomic_weight);
    }
}

// Function to fill the periodic table data
void *fill_periodic_table(void *arg) {
    int i;
    Element *elements = (Element *) arg;

    for (i = 0; i < NUM_ELEMENTS; i++) {
        if (i % 2 == 0) {
            elements[i].symbol[0] = 'A';
            elements[i].symbol[1] = 'a';
            elements[i].symbol[2] = '\0';
        } else {
            elements[i].symbol[0] = 'B';
            elements[i].symbol[1] = 'b';
            elements[i].symbol[2] = '\0';
        }
        elements[i].atomic_number = i;
        elements[i].atomic_weight = (float) i;
        strcpy(elements[i].name, "Element ");
        strcat(elements[i].name, elements[i].symbol);
    }

    return NULL;
}

int main() {
    pthread_t thread_id;
    Element elements[NUM_ELEMENTS];

    // Create a thread to fill the periodic table
    pthread_create(&thread_id, NULL, fill_periodic_table, elements);

    // Wait for the thread to finish
    pthread_join(thread_id, NULL);

    // Print the periodic table
    print_periodic_table(elements, NUM_ELEMENTS);

    return 0;
}