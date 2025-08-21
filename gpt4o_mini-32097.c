//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define NUM_FLOORS 5
#define ELEVATOR_CAPACITY 4

typedef struct {
    int currentFloor;
    int requestedFloor;
    int passengers;
    sem_t passengersSem;
} Elevator;

typedef struct {
    int id;
    int arrivalFloor;
    int destinationFloor;
} Person;

Elevator elevator;
Person *peopleQueue[NUM_FLOORS][ELEVATOR_CAPACITY];
int floors[NUM_FLOORS][ELEVATOR_CAPACITY];
int availableSpots[NUM_FLOORS];

void *elevator_thread(void *arg);
void *person_thread(void *arg);
void request_elevator(Person *p);

int main() {
    pthread_t elevatorTid;
    elevator.currentFloor = 0;
    elevator.passengers = 0;
    sem_init(&elevator.passengersSem, 0, ELEVATOR_CAPACITY);
    
    pthread_create(&elevatorTid, NULL, elevator_thread, NULL);
    
    for (int i = 0; i < NUM_FLOORS; i++) {
        availableSpots[i] = ELEVATOR_CAPACITY;
        for (int j = 0; j < ELEVATOR_CAPACITY; j++) {
            peopleQueue[i][j] = NULL;
        }
    }
    
    // Simulate people requesting the elevator
    for (int i = 0; i < 10; i++) {
        Person *newPerson = (Person *)malloc(sizeof(Person));
        newPerson->id = i;
        newPerson->arrivalFloor = rand() % NUM_FLOORS;
        newPerson->destinationFloor = rand() % NUM_FLOORS;
        if(newPerson->arrivalFloor == newPerson->destinationFloor) {
            newPerson->destinationFloor = (newPerson->destinationFloor + 1) % NUM_FLOORS;
        }
        
        request_elevator(newPerson);
        sleep(1);  // Delay to mimic time between person arrivals
    }
    
    pthread_join(elevatorTid, NULL);
    return 0;
}

void request_elevator(Person *p) {
    int floor = p->arrivalFloor;
    
    for (int i = 0; i < ELEVATOR_CAPACITY; i++) {
        if (peopleQueue[floor][i] == NULL) {
            peopleQueue[floor][i] = p;
            printf("Person %d requested elevator at floor %d to go to floor %d\n", p->id, p->arrivalFloor, p->destinationFloor);
            return;
        }
    }
    
    printf("Floor %d is at maximum capacity. Person %d could not be queued.\n", floor, p->id);
    free(p);
}

void *elevator_thread(void *arg) {
    while (1) {
        for (int i = 0; i < NUM_FLOORS; i++) {
            if (elevator.passengers < ELEVATOR_CAPACITY && availableSpots[i] > 0) {
                // Pick up passengers
                for (int j = 0; j < ELEVATOR_CAPACITY; j++) {
                    if (peopleQueue[i][j] != NULL) {
                        sem_wait(&elevator.passengersSem);
                        elevator.passengers++;
                        availableSpots[i]--;
                        printf("Elevator at floor %d picks up Person %d\n", i, peopleQueue[i][j]->id);
                        free(peopleQueue[i][j]); // Free the Person once they're picked up
                        peopleQueue[i][j] = NULL;
                    }
                }
            }
            
            // Move to the next floor
            sleep(1);
            elevator.currentFloor = i;

            // Drop off passengers
            for (int j = 0; j < ELEVATOR_CAPACITY; j++) {
                if (peopleQueue[i][j] != NULL) {
                    printf("Elevator at floor %d drops off Person %d\n", i, peopleQueue[i][j]->id);
                    elevator.passengers--;
                    availableSpots[i]++;
                    sem_post(&elevator.passengersSem);
                    free(peopleQueue[i][j]);
                    peopleQueue[i][j] = NULL;
                }
            }
        }
    }
    return NULL;
}