//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <getopt.h>

#define MAX_TRAFFIC_LIGHTS 16
#define MAX_STATES 10
#define MAX_TRANSITIONS 100

struct traffic_light {
    int id;
    int state;
    int next_state;
    int timer;
    int transitions[MAX_TRANSITIONS];
};

struct traffic_light_controller {
    int num_traffic_lights;
    struct traffic_light traffic_lights[MAX_TRAFFIC_LIGHTS];
};

struct shared_memory {
    int traffic_light_controller_id;
    struct traffic_light_controller traffic_light_controller;
};

int shmid;
struct shared_memory *shared_memory;

void sighandler(int signum) {
    switch (signum) {
        case SIGINT:
            printf("Caught SIGINT. Exiting program.\n");
            shmdt(shared_memory);
            shmctl(shmid, IPC_RMID, NULL);
            exit(0);
        default:
            printf("Caught unknown signal %d. Ignoring.\n", signum);
    }
}

void update_traffic_lights() {
    for (int i = 0; i < shared_memory->traffic_light_controller.num_traffic_lights; i++) {
        struct traffic_light *traffic_light = &shared_memory->traffic_light_controller.traffic_lights[i];
        if (traffic_light->timer > 0) {
            traffic_light->timer--;
        } else if (traffic_light->state != traffic_light->next_state) {
            traffic_light->state = traffic_light->next_state;
            traffic_light->timer = traffic_light->transitions[traffic_light->state];
        }
    }
}

int main(int argc, char **argv) {
    int opt;
    int num_traffic_lights = 4;
    int num_states = 3;
    int num_transitions = 6;
    while ((opt = getopt(argc, argv, "n:s:t:")) != -1) {
        switch (opt) {
            case 'n':
                num_traffic_lights = atoi(optarg);
                break;
            case 's':
                num_states = atoi(optarg);
                break;
            case 't':
                num_transitions = atoi(optarg);
                break;
        }
    }

    if (num_traffic_lights > MAX_TRAFFIC_LIGHTS) {
        printf("Error: Number of traffic lights cannot exceed %d.\n", MAX_TRAFFIC_LIGHTS);
        exit(1);
    }

    if (num_states > MAX_STATES) {
        printf("Error: Number of states cannot exceed %d.\n", MAX_STATES);
        exit(1);
    }

    if (num_transitions > MAX_TRANSITIONS) {
        printf("Error: Number of transitions cannot exceed %d.\n", MAX_TRANSITIONS);
        exit(1);
    }

    // Create shared memory segment
    shmid = shmget(IPC_PRIVATE, sizeof(struct shared_memory), IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory segment to process
    shared_memory = (struct shared_memory *)shmat(shmid, NULL, 0);
    if (shared_memory == (void *)-1) {
        perror("shmat");
        exit(1);
    }

    // Initialize traffic light controller
    shared_memory->traffic_light_controller.num_traffic_lights = num_traffic_lights;

    for (int i = 0; i < num_traffic_lights; i++) {
        struct traffic_light *traffic_light = &shared_memory->traffic_light_controller.traffic_lights[i];
        traffic_light->id = i;
        traffic_light->state = 0;
        traffic_light->next_state = 0;
        traffic_light->timer = 0;
        for (int j = 0; j < num_states; j++) {
            traffic_light->transitions[j] = 0;
        }
    }

    // Set up signal handler
    signal(SIGINT, sighandler);

    // Main loop
    while (1) {
        update_traffic_lights();
        sleep(1);
    }

    return 0;
}