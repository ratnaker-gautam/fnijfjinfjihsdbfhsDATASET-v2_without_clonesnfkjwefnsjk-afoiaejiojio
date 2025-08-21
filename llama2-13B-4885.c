//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_VALUE -100
#define MAX_VALUE 100

// Definition of the data structure for the curious program
typedef struct {
    int age;
    int income;
    char gender;
    char hobby[20];
} user_data;

// Function to generate random data for the program
void generate_data(user_data *data, int num_data) {
    int i;
    for (i = 0; i < num_data; i++) {
        data[i].age = rand() % 100 + MIN_VALUE;
        data[i].income = rand() % 1000 + MIN_VALUE;
        data[i].gender = 'M' + (rand() % 2);
        strcpy(data[i].hobby, "Random hobby");
        if (rand() % 2) {
            strcat(data[i].hobby, " and drinking tea");
        }
    }
}

// Function to print the data in a creative way
void print_data(user_data data[], int num_data) {
    int i;
    for (i = 0; i < num_data; i++) {
        printf("User %d: Age %d, Income %d, Gender %c, Hobby: %s\n", i, data[i].age, data[i].income, data[i].gender, data[i].hobby);
        if (data[i].hobby[0] == 'M') {
            printf(" 😅");
        } else {
            printf(" 😍");
        }
    }
}

int main() {
    user_data data[100];
    int num_data = 100;

    // Generate random data
    generate_data(data, num_data);

    // Print the data in a creative way
    print_data(data, num_data);

    return 0;
}