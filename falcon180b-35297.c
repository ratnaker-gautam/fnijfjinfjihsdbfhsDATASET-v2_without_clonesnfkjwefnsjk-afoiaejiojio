//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_STEPS 10000000
#define PI 3.14159265358979323846

// Function to calculate the area of a circle
double calculate_area(double radius) {
    return PI * radius * radius;
}

// Function to calculate the circumference of a circle
double calculate_circumference(double radius) {
    return 2 * PI * radius;
}

void *thread_function(void *param) {
    int thread_num = *(int *) param;
    double radius = (double) thread_num / NUM_THREADS * 10;

    double area = calculate_area(radius);
    double circumference = calculate_circumference(radius);

    printf("Thread %d: Radius = %.2f, Area = %.2f, Circumference = %.2f\n",
           thread_num, radius, area, circumference);

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];
    int rc;
    void *status;

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *) i);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            printf("Error: Unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}