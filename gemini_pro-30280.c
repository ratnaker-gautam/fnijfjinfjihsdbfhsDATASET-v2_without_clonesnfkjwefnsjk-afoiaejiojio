//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_CANDS 10
#define MAX_VOTES 1000

struct candidate {
        char name[32];
        uint32_t votes;
};

struct vote {
        uint32_t cand_id;
        uint32_t voter_id;
};

struct election {
        struct candidate cands[MAX_CANDS];
        struct vote votes[MAX_VOTES];
        uint32_t num_cands;
        uint32_t num_votes;
};

static void init_election(struct election *e)
{
        e->num_cands = 0;
        e->num_votes = 0;
}

static int add_candidate(struct election *e, const char *name)
{
        if (e->num_cands >= MAX_CANDS) {
                fprintf(stderr, "Error: too many candidates\n");
                return -1;
        }

        strcpy(e->cands[e->num_cands].name, name);
        e->cands[e->num_cands].votes = 0;
        e->num_cands++;

        return 0;
}

static int add_vote(struct election *e, uint32_t cand_id, uint32_t voter_id)
{
        if (e->num_votes >= MAX_VOTES) {
                fprintf(stderr, "Error: too many votes\n");
                return -1;
        }

        if (cand_id >= e->num_cands) {
                fprintf(stderr, "Error: invalid candidate ID\n");
                return -1;
        }

        e->votes[e->num_votes].cand_id = cand_id;
        e->votes[e->num_votes].voter_id = voter_id;
        e->num_votes++;

        e->cands[cand_id].votes++;

        return 0;
}

static int tally_votes(struct election *e)
{
        uint32_t i;
        uint32_t max_votes = 0;
        uint32_t winner_id = 0;

        for (i = 0; i < e->num_cands; i++) {
                if (e->cands[i].votes > max_votes) {
                        max_votes = e->cands[i].votes;
                        winner_id = i;
                }
        }

        printf("The winner is %s with %u votes\n",
                e->cands[winner_id].name,
                e->cands[winner_id].votes);

        return 0;
}

static void print_help()
{
        fprintf(stderr, "Usage: election [options] <command>\n");
        fprintf(stderr, "Options:\n");
        fprintf(stderr, "        -h         Print this help message\n");
        fprintf(stderr, "        -d         Enable debug mode\n");
        fprintf(stderr, "Commands:\n");
        fprintf(stderr, "        init        Initialize a new election\n");
        fprintf(stderr, "        add_cand    Add a candidate to the election\n");
        fprintf(stderr, "        add_vote    Add a vote to the election\n");
        fprintf(stderr, "        tally       Tally the votes and announce the winner\n");
}

int main(int argc, char **argv)
{
        struct election e;
        int debug = 0;
        int i;

        for (i = 1; i < argc; i++) {
                if (strcmp(argv[i], "-h") == 0) {
                        print_help();
                        return 0;
                } else if (strcmp(argv[i], "-d") == 0) {
                        debug = 1;
                } else if (strcmp(argv[i], "init") == 0) {
                        init_election(&e);
                } else if (strcmp(argv[i], "add_cand") == 0) {
                        if (i + 1 >= argc) {
                                fprintf(stderr, "Error: missing candidate name\n");
                                return -1;
                        }

                        add_candidate(&e, argv[i + 1]);
                        i++;
                } else if (strcmp(argv[i], "add_vote") == 0) {
                        uint32_t cand_id;
                        uint32_t voter_id;

                        if (i + 2 >= argc) {
                                fprintf(stderr, "Error: missing candidate ID and voter ID\n");
                                return -1;
                        }

                        cand_id = atoi(argv[i + 1]);
                        voter_id = atoi(argv[i + 2]);
                        i += 2;

                        add_vote(&e, cand_id, voter_id);
                } else if (strcmp(argv[i], "tally") == 0) {
                        tally_votes(&e);
                } else {
                        fprintf(stderr, "Error: unknown command\n");
                        return -1;
                }
        }

        return 0;
}