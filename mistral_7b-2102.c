//MISTRAL-7B DATASET v1.0 Category: Appointment Scheduler ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RESOURCES 5
#define MAX_APPOINTMENTS 10
#define MAX_DURATION 3

typedef struct {
    int start;
    int end;
} Appointment;

typedef struct {
    int id;
    int capacity;
    Appointment* appointments;
} Resource;

Resource resources[MAX_RESOURCES];
Appointment appointments[MAX_APPOINTMENTS];

void init_resources() {
    for (int i = 0; i < MAX_RESOURCES; ++i) {
        resources[i].id = i + 1;
        resources[i].capacity = 5;
        resources[i].appointments = malloc(resources[i].capacity * sizeof(Appointment));
    }
}

void add_appointment(int resource_id, int start, int duration) {
    if (is_conflicting_appointment(resource_id, start, duration)) {
        printf("Error: Appointment conflicts with an existing appointment.\n");
        return;
    }

    Appointment new_appointment = {start, start + duration};
    resources[resource_id].appointments[resources[resource_id].capacity - 1] = new_appointment;
}

int is_conflicting_appointment(int resource_id, int start, int duration) {
    for (int i = 0; i < resources[resource_id].capacity; ++i) {
        if (resources[resource_id].appointments[i].start <= start &&
            resources[resource_id].appointments[i].end > start) {
            return 1;
        }
    }

    for (int i = 0; i < resources[resource_id].capacity; ++i) {
        if (resources[resource_id].appointments[i].start < start + duration &&
            resources[resource_id].appointments[i].end > start + duration) {
            return 1;
        }
    }

    return 0;
}

void print_schedule(int resource_id) {
    printf("Resource %d:\n", resource_id);
    for (int i = 0; i < resources[resource_id].capacity; ++i) {
        Appointment appt = resources[resource_id].appointments[i];
        printf("Appointment %d: %d-%d\n", i + 1, appt.start, appt.start + appt.end);
    }
}

int main() {
    srand(time(NULL));

    init_resources();

    for (int i = 0; i < 10; ++i) {
        int resource_id = rand() % MAX_RESOURCES;
        int start = rand() % 10 * MAX_DURATION;
        add_appointment(resource_id, start, rand() % MAX_DURATION + 1);
    }

    for (int i = 0; i < MAX_RESOURCES; ++i) {
        print_schedule(i);
        printf("\n");
    }

    return 0;
}