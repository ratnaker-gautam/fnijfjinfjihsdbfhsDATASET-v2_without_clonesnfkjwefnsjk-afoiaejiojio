//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int bag_num = 50;
int day_num = 10;
int plane_capacity = 500;
int bag_weight = 100;

void arrive_bag(int worker, int bag_num) {
    for (int i = 0; i < bag_num; i++) {
        int bag_num = rand() % worker;
        printf("Bag #%d assigned to worker %d\n", bag_num, bag_num);
    }
}

void process_bag(int worker, int bag_num) {
    for (int i = 0; i < bag_num; i++) {
        bag_num = rand() % worker;
        bag_weight -= 1;
        printf("Bag #%d processed by worker %d\n", bag_num, bag_num);
    }
}

void depart_bag(int worker, int bag_num) {
    for (int i = 0; i < bag_num; i++) {
        bag_num = rand() % worker;
        bag_weight -= 1;
        printf("Bag #%d departed by worker %d\n", bag_num, bag_num);
    }
}

int plane_ready(int worker, int bag_num) {
    int sum = 0;
    for (int i = 0; i < bag_num; i++) {
        sum += bag_weight;
    }
    if (sum < plane_capacity) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    int worker[bag_num];
    for (int i = 0; i < bag_num; i++) {
        worker[i] = i;
    }
    for (int i = 0; i < day_num; i++) {
        arrive_bag(worker, bag_num);
        for (int j = 0; j < bag_num; j++) {
            process_bag(worker[j], bag_num);
        }
        for (int j = 0; j < bag_num; j++) {
            depart_bag(worker[j], bag_num);
        }
        for (int j = 0; j < bag_num; j++) {
            if (plane_ready(worker[j], bag_num)) {
                printf("Plane is ready to depart worker %d\n", worker[j]);
            }
        }
    }
    for (int j = 0; j < bag_num; j++) {
        printf("Worker %d's final weight: %d\n", worker[j], bag_weight);
    }
    return 0;
}