//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VOTERS 100
#define MAX_OPTIONS 10

typedef struct {
    int id;
    char name[20];
    int age;
    int gender;
    char address[50];
    int occupation;
} voter_t;

typedef struct {
    int id;
    char name[20];
    int option;
} option_t;

typedef struct {
    int num_voters;
    voter_t voters[MAX_VOTERS];
    int num_options;
    option_t options[MAX_OPTIONS];
} voting_system_t;

void initialize_voting_system(voting_system_t *vs) {
    vs->num_voters = 0;
    vs->num_options = 0;
}

void add_voter(voting_system_t *vs, int id, char name[20], int age, int gender, char address[50], int occupation) {
    if (vs->num_voters >= MAX_VOTERS) {
        printf("Voting system is full, cannot add more voters.\n");
        return;
    }
    vs->voters[vs->num_voters].id = id;
    strncpy(vs->voters[vs->num_voters].name, name, sizeof(vs->voters[vs->num_voters].name));
    vs->voters[vs->num_voters].age = age;
    vs->voters[vs->num_voters].gender = gender;
    strncpy(vs->voters[vs->num_voters].address, address, sizeof(vs->voters[vs->num_voters].address));
    vs->voters[vs->num_voters].occupation = occupation;
    vs->num_voters++;
}

void add_option(voting_system_t *vs, int id, char name[20]) {
    if (vs->num_options >= MAX_OPTIONS) {
        printf("Voting system is full, cannot add more options.\n");
        return;
    }
    vs->options[vs->num_options].id = id;
    strncpy(vs->options[vs->num_options].name, name, sizeof(vs->options[vs->num_options].name));
    vs->num_options++;
}

void print_voting_system(voting_system_t *vs) {
    printf("Voting System:\n");
    printf("Total Voters: %d\n", vs->num_voters);
    for (int i = 0; i < vs->num_voters; i++) {
        printf("Voter %d: %s %d %d %s %d\n", i + 1, vs->voters[i].name, vs->voters[i].age, vs->voters[i].gender, vs->voters[i].address, vs->voters[i].occupation);
    }
    printf("Total Options: %d\n", vs->num_options);
    for (int i = 0; i < vs->num_options; i++) {
        printf("Option %d: %s\n", i + 1, vs->options[i].name);
    }
}

int main() {
    voting_system_t vs;
    initialize_voting_system(&vs);

    add_voter(&vs, 1, "John Doe", 25, 0, "123 Main St", 1);
    add_voter(&vs, 2, "Jane Smith", 30, 1, "456 Elm St", 2);
    add_option(&vs, 1, "Option 1");
    add_option(&vs, 2, "Option 2");
    add_option(&vs, 3, "Option 3");

    print_voting_system(&vs);

    return 0;
}