//LLAMA2-13B DATASET v1.0 Category: Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

int main() {
    int age = 25;
    float height = 1.75;
    char name[] = "Alice";
    char profession[] = "Software Engineer";
    float salary = 100000;
    struct timeval start, end;
    long int duration;

    printf("Hello, my name is %s, and I am %d years old.\n", name, age);
    printf("I am %c tall, and my annual salary is $%0.2f.\n",
           height > 1.8 ? 'T' : 'S', salary);

    // Generate a random profession
    char random_profession[50];
    srand(time(NULL));
    int profession_index = rand() % 5;
    switch (profession_index) {
    case 0:
        strcpy(random_profession, "Software Engineer");
        break;
    case 1:
        strcpy(random_profession, "Data Scientist");
        break;
    case 2:
        strcpy(random_profession, "Artist");
        break;
    case 3:
        strcpy(random_profession, "Athlete");
        break;
    case 4:
        strcpy(random_profession, "Chef");
        break;
    }
    printf("And I work as a %s.\n", random_profession);

    // Calculate the duration of the program
    gettimeofday(&start, NULL);
    while (1) {
        // Do some work
        printf("I am working hard...\n");
    }
    gettimeofday(&end, NULL);
    duration = end.tv_sec - start.tv_sec;
    printf("I have been working for %ld seconds.\n", duration);

    return 0;
}