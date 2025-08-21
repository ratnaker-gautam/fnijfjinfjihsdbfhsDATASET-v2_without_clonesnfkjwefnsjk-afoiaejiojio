//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 10000
#define MAX_CANDIDATES 5

struct Candidate {
    int id;
    char name[50];
};

struct Voter {
    int id;
    int candidateId;
};

struct Database {
    struct Candidate candidates[MAX_CANDIDATES];
    struct Voter voters[MAX_VOTERS];
    int numCandidates;
    int numVoters;
};

void initDatabase(struct Database *db) {
    db->numCandidates = 0;
    db->numVoters = 0;
}

void addCandidate(struct Database *db, struct Candidate candidate) {
    if (db->numCandidates < MAX_CANDIDATES) {
        db->candidates[db->numCandidates] = candidate;
        db->numCandidates++;
    }
}

void addVoter(struct Database *db, struct Voter voter) {
    if (db->numVoters < MAX_VOTERS) {
        db->voters[db->numVoters] = voter;
        db->numVoters++;
    }
}

void vote(struct Database *db, int voterId, int candidateId) {
    if (voterId >= 0 && voterId < db->numVoters && candidateId >= 0 && candidateId < db->numCandidates) {
        db->voters[voterId].candidateId = candidateId;
    } else {
        printf("Invalid voter or candidate ID\n");
    }
}

void countVotes(struct Database *db) {
    int i, votes[MAX_CANDIDATES] = {0};

    for (i = 0; i < db->numVoters; i++) {
        votes[db->voters[i].candidateId]++;
    }

    printf("Vote count:\n");
    for (i = 0; i < db->numCandidates; i++) {
        printf("%s: %d votes\n", db->candidates[i].name, votes[i]);
    }
}

int main() {
    struct Database db;
    initDatabase(&db);

    struct Candidate candidate1 = {"1", "John Doe"};
    struct Candidate candidate2 = {"2", "Jane Doe"};
    struct Candidate candidate3 = {"3", "Bob Smith"};

    addCandidate(&db, candidate1);
    addCandidate(&db, candidate2);
    addCandidate(&db, candidate3);

    struct Voter voter1 = {0, 0};
    voter1.id = 1;

    struct Voter voter2 = {0, 0};
    voter2.id = 2;
    voter2.candidateId = 1;

    addVoter(&db, voter1);
    addVoter(&db, voter2);

    vote(&db, 1, 1); // John Doe receives a vote from voter 1
    vote(&db, 2, 2); // Jane Doe receives a vote from voter 2

    countVotes(&db);

    return 0;
}