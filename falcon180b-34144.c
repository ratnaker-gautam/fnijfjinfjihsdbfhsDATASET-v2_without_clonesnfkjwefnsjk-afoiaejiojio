//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>

#define NUM_ROOMS 5
#define NUM_GHOSTS 3

typedef struct {
    int id;
    char name[20];
    int current_room;
} Person;

typedef struct {
    int id;
    char name[20];
    int num_scares;
    int current_room;
    bool is_scaring;
} Ghost;

typedef struct {
    int id;
    char name[20];
    int current_room;
} Room;

void* ghost_thread(void* arg) {
    Ghost* ghost = (Ghost*) arg;
    while (true) {
        sleep(rand() % 5);
        if (ghost->is_scaring) {
            printf("Ghost %s scares person in room %d!\n", ghost->name, ghost->current_room);
            ghost->num_scares++;
        } else {
            int new_room = rand() % NUM_ROOMS;
            while (new_room == ghost->current_room) {
                new_room = rand() % NUM_ROOMS;
            }
            printf("Ghost %s moves to room %d.\n", ghost->name, new_room);
            ghost->current_room = new_room;
        }
    }
}

void* person_thread(void* arg) {
    Person* person = (Person*) arg;
    while (true) {
        sleep(rand() % 10);
        int new_room = rand() % NUM_ROOMS;
        while (new_room == person->current_room) {
            new_room = rand() % NUM_ROOMS;
        }
        printf("Person %s moves to room %d.\n", person->name, new_room);
        person->current_room = new_room;
    }
}

int main() {
    srand(time(NULL));

    Room rooms[NUM_ROOMS];
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].id = i;
        rooms[i].name[0] = '\0';
    }

    Ghost ghosts[NUM_GHOSTS];
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].id = i;
        sprintf(ghosts[i].name, "Ghost %d", i);
        ghosts[i].num_scares = 0;
        ghosts[i].current_room = rand() % NUM_ROOMS;
        ghosts[i].is_scaring = false;
    }

    Person people[NUM_ROOMS];
    for (int i = 0; i < NUM_ROOMS; i++) {
        people[i].id = i;
        sprintf(people[i].name, "Person %d", i);
        people[i].current_room = i;
    }

    pthread_t threads[NUM_ROOMS + NUM_GHOSTS];

    for (int i = 0; i < NUM_ROOMS; i++) {
        pthread_create(&threads[i], NULL, person_thread, (void*) &people[i]);
    }

    for (int i = 0; i < NUM_GHOSTS; i++) {
        pthread_create(&threads[NUM_ROOMS + i], NULL, ghost_thread, (void*) &ghosts[i]);
    }

    for (int i = 0; i < NUM_ROOMS + NUM_GHOSTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}