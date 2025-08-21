//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// Constants
#define MAX_NAME_LENGTH 20
#define MAX_PASSWORD_LENGTH 20
#define MAX_NUM_AGENTS 10
#define MAX_NUM_MISSIONS 10
#define MAX_MISSION_LENGTH 20

// Agent data structures
typedef struct agent {
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int clearance_level;
    int num_missions_completed;
} agent;

// Mission data structures
typedef struct mission {
    char name[MAX_MISSION_LENGTH];
    int difficulty;
    int reward;
} mission;

// Global variables
agent agents[MAX_NUM_AGENTS];
mission missions[MAX_NUM_MISSIONS];
int num_agents = 0;
int num_missions = 0;

// Function prototypes
void add_agent(char *name, char *password, int clearance_level);
void add_mission(char *name, int difficulty, int reward);
void print_agents();
void print_missions();
void assign_mission(char *agent_name, char *mission_name);
void complete_mission(char *agent_name, char *mission_name);

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Add some agents
    add_agent("James Bond", "007", 10);
    add_agent("Ethan Hunt", "IMF", 9);
    add_agent("Jason Bourne", "Treadstone", 8);

    // Add some missions
    add_mission("Operation Black Eagle", 10, 1000000);
    add_mission("Operation Red Phoenix", 9, 500000);
    add_mission("Operation Blue Sky", 8, 250000);

    // Print the agents
    printf("Agents:\n");
    print_agents();

    // Print the missions
    printf("Missions:\n");
    print_missions();

    // Assign a mission
    assign_mission("James Bond", "Operation Black Eagle");

    // Complete the mission
    complete_mission("James Bond", "Operation Black Eagle");

    return 0;
}

void add_agent(char *name, char *password, int clearance_level) {
    if (num_agents == MAX_NUM_AGENTS) {
        fprintf(stderr, "Error: Maximum number of agents reached.\n");
        return;
    }

    strcpy(agents[num_agents].name, name);
    strcpy(agents[num_agents].password, password);
    agents[num_agents].clearance_level = clearance_level;
    agents[num_agents].num_missions_completed = 0;

    num_agents++;
}

void add_mission(char *name, int difficulty, int reward) {
    if (num_missions == MAX_NUM_MISSIONS) {
        fprintf(stderr, "Error: Maximum number of missions reached.\n");
        return;
    }

    strcpy(missions[num_missions].name, name);
    missions[num_missions].difficulty = difficulty;
    missions[num_missions].reward = reward;

    num_missions++;
}

void print_agents() {
    for (int i = 0; i < num_agents; i++) {
        printf("%s (%d)\n", agents[i].name, agents[i].clearance_level);
    }
}

void print_missions() {
    for (int i = 0; i < num_missions; i++) {
        printf("%s (%d, %d)\n", missions[i].name, missions[i].difficulty, missions[i].reward);
    }
}

void assign_mission(char *agent_name, char *mission_name) {
    int agent_index = -1;
    int mission_index = -1;

    for (int i = 0; i < num_agents; i++) {
        if (strcmp(agents[i].name, agent_name) == 0) {
            agent_index = i;
            break;
        }
    }

    if (agent_index == -1) {
        fprintf(stderr, "Error: Agent not found.\n");
        return;
    }

    for (int i = 0; i < num_missions; i++) {
        if (strcmp(missions[i].name, mission_name) == 0) {
            mission_index = i;
            break;
        }
    }

    if (mission_index == -1) {
        fprintf(stderr, "Error: Mission not found.\n");
        return;
    }

    if (agents[agent_index].clearance_level < missions[mission_index].difficulty) {
        fprintf(stderr, "Error: Agent does not have sufficient clearance level.\n");
        return;
    }

    agents[agent_index].num_missions_completed++;
}

void complete_mission(char *agent_name, char *mission_name) {
    int agent_index = -1;
    int mission_index = -1;

    for (int i = 0; i < num_agents; i++) {
        if (strcmp(agents[i].name, agent_name) == 0) {
            agent_index = i;
            break;
        }
    }

    if (agent_index == -1) {
        fprintf(stderr, "Error: Agent not found.\n");
        return;
    }

    for (int i = 0; i < num_missions; i++) {
        if (strcmp(missions[i].name, mission_name) == 0) {
            mission_index = i;
            break;
        }
    }

    if (mission_index == -1) {
        fprintf(stderr, "Error: Mission not found.\n");
        return;
    }

    agents[agent_index].num_missions_completed--;
}