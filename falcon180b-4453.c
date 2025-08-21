//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <pthread.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_THREADS 10

typedef struct {
    char name[50];
    int age;
    int voter_id;
} Voter;

typedef struct {
    char name[50];
    int id;
} Candidate;

typedef struct {
    int num_candidates;
    Candidate candidates[MAX_CANDIDATES];
    int num_voters;
    Voter voters[MAX_VOTERS];
} Election;

void *create_thread(void *arg) {
    Election *e = (Election *) arg;
    int i;
    for (i = 0; i < e->num_voters; i++) {
        Voter *voter = &e->voters[i];
        int candidate_id = rand() % e->num_candidates;
        Candidate *candidate = &e->candidates[candidate_id];
        printf("Voter %s (%d years old) voted for %s (%d)\n", voter->name, voter->age, candidate->name, candidate->id);
    }
    return NULL;
}

int main() {
    Election e;
    e.num_candidates = 5;
    strcpy(e.candidates[0].name, "Candidate 1");
    e.candidates[0].id = 1;
    strcpy(e.candidates[1].name, "Candidate 2");
    e.candidates[1].id = 2;
    strcpy(e.candidates[2].name, "Candidate 3");
    e.candidates[2].id = 3;
    strcpy(e.candidates[3].name, "Candidate 4");
    e.candidates[3].id = 4;
    strcpy(e.candidates[4].name, "Candidate 5");
    e.candidates[4].id = 5;

    e.num_voters = 50;
    int i;
    for (i = 0; i < e.num_voters; i++) {
        Voter *voter = &e.voters[i];
        sprintf(voter->name, "Voter %d", i + 1);
        voter->age = rand() % 100;
        voter->voter_id = i;
    }

    pthread_t threads[MAX_THREADS];
    int num_threads = 0;

    while (num_threads < MAX_THREADS && e.num_voters > 0) {
        pthread_create(&threads[num_threads], NULL, create_thread, &e);
        num_threads++;
        e.num_voters--;
    }

    while (num_threads > 0) {
        pthread_join(threads[--num_threads], NULL);
    }

    return 0;
}