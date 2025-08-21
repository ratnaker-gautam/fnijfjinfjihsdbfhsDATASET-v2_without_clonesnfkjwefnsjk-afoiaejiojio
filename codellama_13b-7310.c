//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store information about a person
typedef struct {
    int age;
    float weight;
    float height;
    float bmi;
} Person;

// Define a function to calculate the BMI of a person
float calculate_bmi(Person* p) {
    p->bmi = p->weight / (p->height * p->height);
    return p->bmi;
}

// Define a function to determine if a person is overweight or not
int is_overweight(Person* p) {
    if (p->bmi > 25) {
        return 1;
    } else {
        return 0;
    }
}

// Define a function to print the BMI and weight status of a person
void print_bmi_and_weight_status(Person* p) {
    printf("BMI: %.2f\n", p->bmi);
    if (is_overweight(p)) {
        printf("Weight status: Overweight\n");
    } else {
        printf("Weight status: Normal\n");
    }
}

int main() {
    // Declare a person
    Person p;

    // Initialize the person's information
    p.age = 25;
    p.weight = 65.5;
    p.height = 1.7;

    // Calculate the BMI of the person
    calculate_bmi(&p);

    // Print the BMI and weight status of the person
    print_bmi_and_weight_status(&p);

    return 0;
}