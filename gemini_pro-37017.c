//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags that can be processed per hour
#define MAX_BAGS_PER_HOUR 1200

// Define the maximum number of hours that the simulation will run
#define MAX_HOURS 10

// Define the probability that a bag will be lost
#define PROBABILITY_OF_LOST_BAG 0.01

// Define the probability that a bag will be delayed
#define PROBABILITY_OF_DELAYED_BAG 0.05

// Create a struct to represent a bag
typedef struct bag {
    int id;
    int weight;
    int destination;
    int arrival_time;
    int departure_time;
    int status; // 0 = lost, 1 = delayed, 2 = delivered
} bag;

// Create a queue to represent the bags that are waiting to be processed
typedef struct queue {
    bag *bags;
    int front;
    int rear;
    int size;
} queue;

// Create a function to initialize the queue
void initialize_queue(queue *q) {
    q->bags = (bag *)malloc(MAX_BAGS_PER_HOUR * sizeof(bag));
    q->front = 0;
    q->rear = 0;
    q->size = 0;
}

// Create a function to enqueue a bag
void enqueue(queue *q, bag b) {
    if (q->size == MAX_BAGS_PER_HOUR) {
        printf("Queue is full!\n");
        return;
    }

    q->bags[q->rear] = b;
    q->rear = (q->rear + 1) % MAX_BAGS_PER_HOUR;
    q->size++;
}

// Create a function to dequeue a bag
bag dequeue(queue *q) {
    if (q->size == 0) {
        printf("Queue is empty!\n");
        return;
    }

    bag b = q->bags[q->front];
    q->front = (q->front + 1) % MAX_BAGS_PER_HOUR;
    q->size--;

    return b;
}

// Create a function to simulate the baggage handling process
void simulate_baggage_handling(queue *q) {
    // Create a random number generator
    srand(time(NULL));

    // Loop through the hours of the simulation
    for (int i = 0; i < MAX_HOURS; i++) {

        // Generate a random number of bags that arrive during the hour
        int num_bags = rand() % MAX_BAGS_PER_HOUR;

        // Create bags and enqueue them
        for (int j = 0; j < num_bags; j++) {
            bag b;
            b.id = j;
            b.weight = rand() % 50;
            b.destination = rand() % 10;
            b.arrival_time = i;
            b.departure_time = -1;
            b.status = 2; // Assume all bags are delivered by default

            // Randomly determine if the bag is lost or delayed
            if ((double)rand() / RAND_MAX < PROBABILITY_OF_LOST_BAG) {
                b.status = 0;
            } else if ((double)rand() / RAND_MAX < PROBABILITY_OF_DELAYED_BAG) {
                b.status = 1;
            }

            enqueue(q, b);
        }

        // Dequeue bags and process them
        while (q->size > 0) {
            bag b = dequeue(q);

            // Simulate the processing of the bag
            b.departure_time = i;

            // Print the status of the bag
            switch (b.status) {
                case 0:
                    printf("Bag %d lost.\n", b.id);
                    break;
                case 1:
                    printf("Bag %d delayed.\n", b.id);
                    break;
                case 2:
                    printf("Bag %d delivered.\n", b.id);
                    break;
            }
        }
    }
}

// Create a function to print the results of the simulation
void print_results(queue *q) {
    // Print the number of bags that were processed
    printf("Number of bags processed: %d\n", q->size);

    // Print the number of bags that were lost
    int num_lost_bags = 0;
    for (int i = 0; i < q->size; i++) {
        if (q->bags[i].status == 0) {
            num_lost_bags++;
        }
    }
    printf("Number of bags lost: %d\n", num_lost_bags);

    // Print the number of bags that were delayed
    int num_delayed_bags = 0;
    for (int i = 0; i < q->size; i++) {
        if (q->bags[i].status == 1) {
            num_delayed_bags++;
        }
    }
    printf("Number of bags delayed: %d\n", num_delayed_bags);
}

// Main function
int main() {
    // Create a queue to represent the bags that are waiting to be processed
    queue q;
    initialize_queue(&q);

    // Simulate the baggage handling process
    simulate_baggage_handling(&q);

    // Print the results of the simulation
    print_results(&q);

    return 0;
}