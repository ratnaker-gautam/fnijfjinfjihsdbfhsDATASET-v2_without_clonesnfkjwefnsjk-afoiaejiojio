//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_ROOMS 5
#define NUM_THREADS 10

typedef struct {
    int id;
    char name[20];
    int current_room;
} Person;

typedef struct {
    int num_people;
    Person people[NUM_THREADS];
} Room;

Room rooms[NUM_ROOMS];
pthread_mutex_t room_mutex[NUM_ROOMS];

void *person_thread(void *arg) {
    Person *person = (Person *) arg;
    int i;

    for (i = 0; i < NUM_ROOMS; i++) {
        pthread_mutex_lock(&room_mutex[i]);
        if (rooms[i].num_people < 5) {
            rooms[i].num_people++;
            person->current_room = i;
            break;
        }
        pthread_mutex_unlock(&room_mutex[i]);
    }

    printf("Person %d is in room %d\n", person->id, person->current_room);
    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_ROOMS; i++) {
        pthread_mutex_init(&room_mutex[i], NULL);
        rooms[i].num_people = 0;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        Person *person = &rooms[0].people[i];
        person->id = i + 1;
        strcpy(person->name, "Person");
        person->current_room = -1;

        pthread_create(&threads[i], NULL, person_thread, (void *) person);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}