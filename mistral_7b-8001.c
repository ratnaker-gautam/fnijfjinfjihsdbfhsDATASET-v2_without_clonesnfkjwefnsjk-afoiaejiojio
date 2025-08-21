//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VOTERS 1000
#define MAX_OPTIONS 5

typedef struct {
    int voter_id;
    int option[MAX_OPTIONS];
    int votes_cast;
} Voter;

typedef struct {
    char name[50];
    int votes;
} Option;

Voter voters[MAX_VOTERS];
Option options[MAX_OPTIONS];

void initialize_voters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].voter_id = i + 1;
        voters[i].votes_cast = 0;
    }
}

void initialize_options(char names[]) {
    int num_options = 0;
    char token[50];

    strtok(names, ",");
    strcpy(options[num_options].name, strtok(NULL, ":"));

    while (strtok(NULL, ",")) {
        num_options++;
        options[num_options].name[strlen(options[num_options].name)] = '\0';
        strcpy(options[num_options].name + strlen(options[num_options].name), ":");
        strcpy(options[num_options].name + strlen(options[num_options].name), strtok(NULL, ","));
        options[num_options].votes = 0;
    }

    options[num_options].name[strlen(options[num_options].name)] = '\0';
}

void vote(int voter_id, int option_num) {
    voters[voter_id - 1].option[voters[voter_id - 1].votes_cast] = option_num;
    voters[voter_id - 1].votes_cast++;
    options[option_num].votes++;
}

void print_results() {
    printf("\n===============================================================\n");
    printf("|                             RESULTS                           |\n");
    printf("===============================================================\n");

    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("| %-25s | %-5d votes | \n", options[i].name, options[i].votes);
    }

    printf("\n===============================================================\n");
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage : %s <comma-separated-list-of-option-names:option1:option2:...>\n", argv[0]);
        return 1;
    }

    srand(time(NULL));

    initialize_voters();
    initialize_options(argv[1]);

    for (int i = 1; i <= MAX_VOTERS; i++) {
        int voter = rand() % (MAX_VOTERS - 1) + 1;
        int option = rand() % MAX_OPTIONS;
        vote(voter, option);
    }

    print_results();

    return 0;
}