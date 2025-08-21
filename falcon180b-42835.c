//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000
#define MAX_TEMP 1000

struct data {
    time_t timestamp;
    double temperature;
};

struct data data[N];
int n = 0;

void init() {
    srand(time(0));
    for (int i = 0; i < N; i++) {
        data[i].timestamp = rand() % (MAX_TEMP / 10);
        data[i].temperature = rand() % MAX_TEMP;
    }
}

void show_data() {
    for (int i = 0; i < n; i++) {
        printf("%ld %.2lf\n", data[i].timestamp, data[i].temperature);
    }
}

int main() {
    init();
    show_data();

    int choice;
    while (1) {
        printf("1. Add data\n2. Show data\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            if (n >= N) {
                printf("Error: Data is full.\n");
            } else {
                printf("Enter temperature: ");
                double temp = rand() % MAX_TEMP;
                data[n].timestamp = rand() % (MAX_TEMP / 10);
                data[n].temperature = temp;
                n++;
                printf("Data added.\n");
            }
            break;
        case 2:
            show_data();
            break;
        case 3:
            exit(0);
        default:
            printf("Error: Invalid choice.\n");
        }
    }

    return 0;
}