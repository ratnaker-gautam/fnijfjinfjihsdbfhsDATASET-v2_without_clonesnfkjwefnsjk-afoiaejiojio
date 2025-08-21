//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STEPS 10000
#define MAX_SLEEP 24*60*60 // 24 hours

typedef struct {
    int steps;
    int sleep;
    time_t timestamp;
} FitnessData;

void initFitnessData(FitnessData* data) {
    data->steps = 0;
    data->sleep = 0;
    time(&data->timestamp);
}

void printFitnessData(const FitnessData* data) {
    printf("Steps: %d\n", data->steps);
    printf("Sleep: %d hours\n", data->sleep/3600);
    printf("Timestamp: %s\n", ctime(&data->timestamp));
}

int main() {
    FitnessData fitnessData;
    initFitnessData(&fitnessData);

    while(1) {
        int choice;
        printf("1. Record steps\n");
        printf("2. Record sleep\n");
        printf("3. View fitness data\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                int steps;
                printf("Enter number of steps: ");
                scanf("%d", &steps);
                if(steps > 0 && steps <= MAX_STEPS) {
                    fitnessData.steps += steps;
                    printf("Steps recorded successfully.\n");
                } else {
                    printf("Invalid input.\n");
                }
                break;
            case 2:
                int sleep;
                printf("Enter number of hours slept: ");
                scanf("%d", &sleep);
                if(sleep > 0 && sleep <= MAX_SLEEP) {
                    fitnessData.sleep += sleep;
                    printf("Sleep recorded successfully.\n");
                } else {
                    printf("Invalid input.\n");
                }
                break;
            case 3:
                printFitnessData(&fitnessData);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}