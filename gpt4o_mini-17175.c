//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_FLOORS 10
#define ELEVATOR_CAPACITY 5

// Define elevator states
enum ElevatorState {
    IDLE, MOVING_UP, MOVING_DOWN
};

// Structure to represent the elevator
typedef struct {
    int current_floor;
    int target_floor;
    int passenger_count;
    int passengers[ELEVATOR_CAPACITY];
    enum ElevatorState state;
    sem_t mutex;
} Elevator;

// Structure to represent a request
typedef struct {
    int floor;
    int direction; // 1 for up, -1 for down
} Request;

// Circular queue for managing requests
Request requestQueue[MAX_FLOORS * 2];
int front = 0, rear = 0;

// Function prototypes
void initialize_elevator(Elevator* elevator);
void enqueue_request(int floor, int direction);
Request dequeue_request();
void* elevator_control(void* param);
void make_request(int floor, int direction);
void display_state(Elevator* elevator);

int main() {
    Elevator elevator;
    initialize_elevator(&elevator);
    
    pthread_t elevator_thread;
    sem_init(&elevator.mutex, 0, 1);

    pthread_create(&elevator_thread, NULL, elevator_control, (void*)&elevator);

    // Simulating random requests
    for (int i = 0; i < 20; i++) {
        int floor = rand() % MAX_FLOORS; // Random floor between 0 and MAX_FLOORS - 1
        int direction = (rand() % 2 == 0) ? 1 : -1; // Random direction
        make_request(floor, direction);
        sleep(1); // Wait a bit before next request
    }

    pthread_join(elevator_thread, NULL);
    sem_destroy(&elevator.mutex);
    return 0;
}

void initialize_elevator(Elevator* elevator) {
    elevator->current_floor = 0;
    elevator->target_floor = 0;
    elevator->passenger_count = 0;
    elevator->state = IDLE;
    for (int i = 0; i < ELEVATOR_CAPACITY; i++) {
        elevator->passengers[i] = -1; // -1 indicates empty
    }
}

void enqueue_request(int floor, int direction) {
    Request new_request = {floor, direction};
    requestQueue[rear++] = new_request;
    if (rear == MAX_FLOORS * 2) rear = 0; // Circular queue behavior
}

Request dequeue_request() {
    Request request = requestQueue[front++];
    if (front == MAX_FLOORS * 2) front = 0; // Circular queue behavior
    return request;
}

void* elevator_control(void* param) {
    Elevator* elevator = (Elevator*)param;

    while(1) {
        if (elevator->passenger_count < ELEVATOR_CAPACITY) {
            sem_wait(&elevator->mutex);
            if (front != rear) { // There are requests to process
                Request request = dequeue_request();
                elevator->target_floor = request.floor;
                elevator->state = (elevator->target_floor > elevator->current_floor) ? MOVING_UP : MOVING_DOWN;

                // Move towards the target floor
                while (elevator->current_floor != elevator->target_floor) {
                    display_state(elevator);
                    sleep(1); // Simulate delay of moving to the next floor
                    elevator->current_floor += (elevator->state == MOVING_UP) ? 1 : -1;
                }
                elevator->state = IDLE; // Arrived at the target floor
                display_state(elevator);
                
                // Load/unload passengers
                if (elevator->target_floor == elevator->current_floor) {
                    if (elevator->passenger_count < ELEVATOR_CAPACITY) {
                        printf("Loading passenger at floor %d\n", elevator->current_floor);
                        elevator->passengers[elevator->passenger_count++] = elevator->passenger_count + 1; // Simulate loading a passenger
                    } else {
                        printf("Elevator full at floor %d\n", elevator->current_floor);
                    }
                }
            }
            sem_post(&elevator->mutex);
        } else {
            printf("Elevator waiting for requests...\n");
            sleep(2); // Wait before checking for requests again
        }
    }
    return NULL;
}

void make_request(int floor, int direction) {
    enqueue_request(floor, direction);
    printf("Request made to floor %d going %s.\n", floor, direction == 1 ? "up" : "down");
}

void display_state(Elevator* elevator) {
    printf("Elevator is currently on floor %d, states: ", elevator->current_floor);
    switch (elevator->state) {
        case IDLE: printf("IDLE\n"); break;
        case MOVING_UP: printf("MOVING UP\n"); break;
        case MOVING_DOWN: printf("MOVING DOWN\n"); break;
    }
}