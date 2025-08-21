//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>
#include <pthread.h>
#include <assert.h>

#define MAX_FLOORS      10
#define MAX_ELEVATORS     5
#define MAX_PEOPLE       20

#define UP    false
#define DOWN  true

typedef struct {
    int     floor;
    bool    direction;
    int     people;
} Elevator;

typedef struct {
    int     floor;
    int     elevs;
} Person;

typedef struct {
    Elevator    evs[MAX_ELEVATORS];
    Person      ps[MAX_PEOPLE];
    pthread_t   ts[MAX_ELEVATORS];
    pthread_mutex_t  m;
    int        max_floors;
    int        max_elevs;
    int        max_people;
} Building;

static Building    b;

static void elevator (void *);

static void person (void *);

static void initialise () {
    pthread_mutex_init(&b.m, NULL);
    b.max_floors    = MAX_FLOORS;
    b.max_elevs     = MAX_ELEVATORS;
    b.max_people    = MAX_PEOPLE;
    for (int i=0; i<MAX_ELEVATORS; i++) {
        b.evs[i].floor    = 0;
        b.evs[i].direction = UP;
        b.evs[i].people   = 0;
    }
    for (int i=0; i<MAX_PEOPLE; i++) {
        b.ps[i].floor    = rand()%MAX_FLOORS;
        b.ps[i].elevs    = -1;
    }
}

static void start () {
    for (int i=0; i<MAX_ELEVATORS; i++) {
        pthread_create(&b.ts[i], NULL, (void *(*)(void *))elevator, (void *)i);
    }
    for (int i=0; i<MAX_PEOPLE; i++) {
        pthread_create(&b.ts[i], NULL, (void *(*)(void *))person, (void *)i);
    }
    for (int i=0; i<MAX_PEOPLE; i++) {
        pthread_join(b.ts[i], NULL);
    }
    for (int i=0; i<MAX_ELEVATORS; i++) {
        pthread_join(b.ts[i], NULL);
    }
}

static void elevator (void *e) {
    int i = (int)e;
    int v = (b.evs[i].direction == UP) ? 1 : -1;
    while (true) {
        pthread_mutex_lock(&b.m);
        for (int j=0; j<MAX_PEOPLE; j++) {
            if (b.ps[j].floor == b.evs[i].floor && b.ps[j].elevs == -1) {
                b.ps[j].elevs = i;
                b.evs[i].people++;
            }
        }
        if (b.evs[i].floor == 0) {
            b.evs[i].direction = UP;
            v = 1;
        }
        if (b.evs[i].floor == b.max_floors) {
            b.evs[i].direction = DOWN;
            v = -1;
        }
        b.evs[i].floor += v;
        for (int j=0; j<MAX_PEOPLE; j++) {
            if (b.ps[j].floor == b.evs[i].floor && b.ps[j].elevs == i) {
                b.ps[j].elevs = -1;
                b.evs[i].people--;
            }
        }
        pthread_mutex_unlock(&b.m);
        sleep(1);
    }
}

static void person (void *p) {
    int i = (int)p;
    while (true) {
        if (b.ps[i].elevs != -1) {
            pthread_mutex_lock(&b.m);
            b.ps[i].floor = b.evs[b.ps[i].elevs].floor;
            pthread_mutex_unlock(&b.m);
        }
        if (b.ps[i].floor == 0) {
            b.ps[i].elevs = -1;
        }
        sleep(1);
    }
}

int main () {
    srand (time(NULL));
    initialise();
    start();
    return (0);
}