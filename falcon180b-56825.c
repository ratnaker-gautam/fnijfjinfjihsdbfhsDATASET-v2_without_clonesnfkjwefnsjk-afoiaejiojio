//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGGAGES 100
#define NUM_DESTINATIONS 5
#define NUM_WORKERS 10

typedef struct {
    int id;
    char origin;
    char destination;
    int weight;
    char status;
} Baggage;

typedef struct {
    char name;
    int workload;
} Worker;

Baggage baggages[NUM_BAGGAGES];
Worker workers[NUM_WORKERS];
char destinations[NUM_DESTINATIONS] = {'A', 'B', 'C', 'D', 'E'};

void generateBaggages() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGGAGES; i++) {
        baggages[i].id = i;
        baggages[i].origin = 'X';
        baggages[i].destination = destinations[rand() % NUM_DESTINATIONS];
        baggages[i].weight = rand() % 50 + 1;
        baggages[i].status = 'U';
    }
}

void assignWorkers() {
    int workload = NUM_BAGGAGES / NUM_WORKERS;
    for (int i = 0; i < NUM_WORKERS; i++) {
        workers[i].name = 'W' + (char) (i + 65);
        workers[i].workload = workload;
    }
}

void printBaggages() {
    printf("Baggage List:\n");
    printf("ID\tOrigin\tDestination\tWeight\tStatus\n");
    for (int i = 0; i < NUM_BAGGAGES; i++) {
        printf("%d\t%c\t%c\t%d\t%c\n", baggages[i].id, baggages[i].origin, baggages[i].destination, baggages[i].weight, baggages[i].status);
    }
}

void printWorkers() {
    printf("\nWorker List:\n");
    printf("Name\tWorkload\n");
    for (int i = 0; i < NUM_WORKERS; i++) {
        printf("%c\t%d\n", workers[i].name, workers[i].workload);
    }
}

void sortBaggagesByDestination() {
    for (int i = 0; i < NUM_BAGGAGES; i++) {
        for (int j = i + 1; j < NUM_BAGGAGES; j++) {
            if (baggages[i].destination > baggages[j].destination) {
                Baggage temp = baggages[i];
                baggages[i] = baggages[j];
                baggages[j] = temp;
            }
        }
    }
}

void distributeWorkload() {
    int count = 0;
    for (int i = 0; i < NUM_BAGGAGES; i++) {
        for (int j = 0; j < NUM_WORKERS; j++) {
            if (baggages[i].destination == workers[j].name) {
                baggages[i].status = 'A';
                workers[j].workload--;
                count++;
                break;
            }
        }
        if (count == NUM_WORKERS) break;
    }
}

int main() {
    generateBaggages();
    assignWorkers();
    printBaggages();
    printWorkers();
    sortBaggagesByDestination();
    distributeWorkload();
    return 0;
}