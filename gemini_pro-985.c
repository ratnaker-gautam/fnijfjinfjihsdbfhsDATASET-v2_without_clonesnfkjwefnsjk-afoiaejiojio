//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

#define NR_FLOORS 10
#define NR_ELEVATORS 3
#define MAX_PERSONS 100

typedef struct {
    int floor;
    int direction;
} person_t;

typedef struct {
    int floor;
    int nr_persons;
    person_t persons[MAX_PERSONS];
} elevator_t;

int main() {
    // Create the message queue.
    int mqid = msgget(IPC_PRIVATE, IPC_CREAT | 0666);
    if (mqid == -1) {
        perror("msgget");
        return EXIT_FAILURE;
    }

    // Create the elevators.
    elevator_t elevators[NR_ELEVATORS];
    for (int i = 0; i < NR_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].nr_persons = 0;
    }

    // Create the persons.
    person_t persons[MAX_PERSONS];
    for (int i = 0; i < MAX_PERSONS; i++) {
        persons[i].floor = rand() % NR_FLOORS;
        persons[i].direction = rand() % 2;
    }

    // Simulate the elevator system.
    while (1) {
        // Check for persons waiting for an elevator.
        for (int i = 0; i < MAX_PERSONS; i++) {
            if (persons[i].floor != -1) {
                // Send a message to an elevator.
                msgsnd(mqid, &persons[i], sizeof(person_t), 0);
            }
        }

        // Check for elevators that have reached their destination.
        for (int i = 0; i < NR_ELEVATORS; i++) {
            if (elevators[i].floor == elevators[i].persons[elevators[i].nr_persons - 1].floor) {
                // Unload the persons.
                for (int j = 0; j < elevators[i].nr_persons; j++) {
                    persons[j].floor = -1;
                }
                elevators[i].nr_persons = 0;
            }
        }

        // Move the elevators.
        for (int i = 0; i < NR_ELEVATORS; i++) {
            if (elevators[i].nr_persons > 0) {
                if (elevators[i].persons[elevators[i].nr_persons - 1].direction == 0) {
                    elevators[i].floor--;
                } else {
                    elevators[i].floor++;
                }
            }
        }

        // Sleep for a while.
        sleep(1);
    }

    // Destroy the message queue.
    msgctl(mqid, IPC_RMID, NULL);

    return EXIT_SUCCESS;
}