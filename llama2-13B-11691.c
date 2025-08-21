//LLAMA2-13B DATASET v1.0 Category: Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define ALphabetSize 26

// Definition of the probability distribution
float prob[ALphabetSize][ALphabetSize] = {
    {0.25, 0.25, 0.25, 0.25, 0.25, 0.25, 0.25, 0.25, 0.25, 0.25}, // P(a)
    {0.25, 0.33, 0.21, 0.13, 0.25, 0.31, 0.37, 0.33, 0.39, 0.35}, // P(b)
    {0.21, 0.25, 0.29, 0.21, 0.25, 0.31, 0.37, 0.39, 0.41, 0.35}, // P(c)
    {0.13, 0.21, 0.29, 0.37, 0.35, 0.41, 0.47, 0.53, 0.59, 0.55}  // P(d)
};

// Definition of the message
char message[MAX_LENGTH];

// Definition of the random number generator
float random_num;

// Function to generate the message
void generate_message() {
    int i, j;
    for (i = 0; i < MAX_LENGTH; i++) {
        random_num = (float)rand() / RAND_MAX;
        for (j = 0; j < ALphabetSize; j++) {
            if (random_num < prob[j][i]) {
                message[i] = (char)j;
                break;
            }
        }
    }
}

// Function to calculate the entropy of the message
float calculate_entropy() {
    int i, j;
    float entropy = 0;
    for (i = 0; i < MAX_LENGTH; i++) {
        entropy += -prob[message[i]][message[i]];
    }
    return entropy;
}

int main() {
    srand(time(0));
    generate_message();
    printf("The message is: %s\n", message);
    printf("Entropy: %f\n", calculate_entropy());
    return 0;
}