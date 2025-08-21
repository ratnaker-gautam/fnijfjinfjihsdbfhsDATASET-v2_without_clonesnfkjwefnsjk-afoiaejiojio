//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: careful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_BAGS 100
#define MAX_CHECK_IN_COUNTERS 10
#define MAX_SECURITY_LINES 5
#define MAX_BAGGAGE_CLAIM_BELTS 10

typedef struct bag {
    int id;
    int weight;
    int destination;
    int status;
} bag;

typedef struct check_in_counter {
    int id;
    int queue_length;
    bag *queue[MAX_BAGS];
} check_in_counter;

typedef struct security_line {
    int id;
    int queue_length;
    bag *queue[MAX_BAGS];
} security_line;

typedef struct baggage_claim_belt {
    int id;
    int queue_length;
    bag *queue[MAX_BAGS];
} baggage_claim_belt;

check_in_counter check_in_counters[MAX_CHECK_IN_COUNTERS];
security_line security_lines[MAX_SECURITY_LINES];
baggage_claim_belt baggage_claim_belts[MAX_BAGGAGE_CLAIM_BELTS];

bag bags[MAX_BAGS];

int num_bags = 0;
int num_check_in_counters = 0;
int num_security_lines = 0;
int num_baggage_claim_belts = 0;

void init_simulation() {
    for (int i = 0; i < MAX_CHECK_IN_COUNTERS; i++) {
        check_in_counters[i].id = i;
        check_in_counters[i].queue_length = 0;
    }

    for (int i = 0; i < MAX_SECURITY_LINES; i++) {
        security_lines[i].id = i;
        security_lines[i].queue_length = 0;
    }

    for (int i = 0; i < MAX_BAGGAGE_CLAIM_BELTS; i++) {
        baggage_claim_belts[i].id = i;
        baggage_claim_belts[i].queue_length = 0;
    }

    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 50 + 1;
        bags[i].destination = rand() % 100 + 1;
        bags[i].status = 0;
    }

    num_bags = MAX_BAGS;
    num_check_in_counters = MAX_CHECK_IN_COUNTERS;
    num_security_lines = MAX_SECURITY_LINES;
    num_baggage_claim_belts = MAX_BAGGAGE_CLAIM_BELTS;
}

void run_simulation() {
    while (num_bags > 0) {
        // Check in bags
        for (int i = 0; i < num_check_in_counters; i++) {
            if (check_in_counters[i].queue_length > 0) {
                bag *bag = check_in_counters[i].queue[0];
                bag->status = 1;
                num_bags--;
                check_in_counters[i].queue_length--;
                for (int j = 0; j < check_in_counters[i].queue_length; j++) {
                    check_in_counters[i].queue[j] = check_in_counters[i].queue[j + 1];
                }
            }
        }

        // Send bags to security
        for (int i = 0; i < num_check_in_counters; i++) {
            if (check_in_counters[i].queue_length > 0 && security_lines[i].queue_length < MAX_BAGS) {
                bag *bag = check_in_counters[i].queue[0];
                security_lines[i].queue[security_lines[i].queue_length] = bag;
                security_lines[i].queue_length++;
                check_in_counters[i].queue_length--;
                for (int j = 0; j < check_in_counters[i].queue_length; j++) {
                    check_in_counters[i].queue[j] = check_in_counters[i].queue[j + 1];
                }
            }
        }

        // Check bags through security
        for (int i = 0; i < num_security_lines; i++) {
            if (security_lines[i].queue_length > 0) {
                bag *bag = security_lines[i].queue[0];
                bag->status = 2;
                security_lines[i].queue_length--;
                for (int j = 0; j < security_lines[i].queue_length; j++) {
                    security_lines[i].queue[j] = security_lines[i].queue[j + 1];
                }
            }
        }

        // Send bags to baggage claim
        for (int i = 0; i < num_security_lines; i++) {
            if (security_lines[i].queue_length > 0 && baggage_claim_belts[i].queue_length < MAX_BAGS) {
                bag *bag = security_lines[i].queue[0];
                baggage_claim_belts[i].queue[baggage_claim_belts[i].queue_length] = bag;
                baggage_claim_belts[i].queue_length++;
                security_lines[i].queue_length--;
                for (int j = 0; j < security_lines[i].queue_length; j++) {
                    security_lines[i].queue[j] = security_lines[i].queue[j + 1];
                }
            }
        }

        // Claim bags
        for (int i = 0; i < num_baggage_claim_belts; i++) {
            if (baggage_claim_belts[i].queue_length > 0) {
                bag *bag = baggage_claim_belts[i].queue[0];
                bag->status = 3;
                baggage_claim_belts[i].queue_length--;
                for (int j = 0; j < baggage_claim_belts[i].queue_length; j++) {
                    baggage_claim_belts[i].queue[j] = baggage_claim_belts[i].queue[j + 1];
                }
            }
        }

        // Sleep for 1 second
        sleep(1);
    }
}

void print_results() {
    printf("Simulation results:\n");
    printf("Number of bags: %d\n", num_bags);
    printf("Number of check-in counters: %d\n", num_check_in_counters);
    printf("Number of security lines: %d\n", num_security_lines);
    printf("Number of baggage claim belts: %d\n", num_baggage_claim_belts);
}

int main() {
    srand(time(NULL));
    init_simulation();
    run_simulation();
    print_results();
    return 0;
}