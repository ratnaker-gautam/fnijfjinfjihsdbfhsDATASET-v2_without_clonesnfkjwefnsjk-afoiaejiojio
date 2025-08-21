//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>
#include <fcntl.h>
#include <termios.h>

#define COMMAND_SIZE 100
#define MAX_RETRIES 5

typedef enum { IDLE, TAKEOFF, LAND, MOVE_LEFT, MOVE_RIGHT, MOVE_FORWARD, MOVE_BACKWARD, QUIT } DroneCommand;

typedef struct {
    DroneCommand cmd;
    pthread_mutex_t lock;
    bool ready;
} DroneControl;

void initialize_control(DroneControl *control) {
    control->cmd = IDLE;
    control->ready = false;
    pthread_mutex_init(&(control->lock), NULL);
}

void *listen_for_commands(void *arg) {
    DroneControl *control = (DroneControl *)arg;
    char command[COMMAND_SIZE];

    while (1) {
        printf("Enter command: ");
        fgets(command, COMMAND_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        DroneCommand new_command = IDLE;

        if (strcmp(command, "takeoff") == 0) {
            new_command = TAKEOFF;
        } else if (strcmp(command, "land") == 0) {
            new_command = LAND;
        } else if (strcmp(command, "left") == 0) {
            new_command = MOVE_LEFT;
        } else if (strcmp(command, "right") == 0) {
            new_command = MOVE_RIGHT;
        } else if (strcmp(command, "forward") == 0) {
            new_command = MOVE_FORWARD;
        } else if (strcmp(command, "backward") == 0) {
            new_command = MOVE_BACKWARD;
        } else if (strcmp(command, "quit") == 0) {
            new_command = QUIT;
        } else {
            printf("Unknown command: %s\n", command);
            continue;
        }

        pthread_mutex_lock(&(control->lock));
        control->cmd = new_command;
        control->ready = true;
        pthread_mutex_unlock(&(control->lock));
    }
    return NULL;
}

void execute_command(DroneControl *control) {
    int retries = 0;

    while (1) {
        pthread_mutex_lock(&(control->lock));
        if (control->ready) {
            control->ready = false;
            pthread_mutex_unlock(&(control->lock));

            switch (control->cmd) {
                case TAKEOFF:
                    printf("Drone taking off...\n");
                    // Simulate command execution with a random success or failure
                    break;

                case LAND:
                    printf("Drone landing...\n");
                    break;

                case MOVE_LEFT:
                    printf("Drone moving left...\n");
                    break;

                case MOVE_RIGHT:
                    printf("Drone moving right...\n");
                    break;

                case MOVE_FORWARD:
                    printf("Drone moving forward...\n");
                    break;

                case MOVE_BACKWARD:
                    printf("Drone moving backward...\n");
                    break;

                case QUIT:
                    printf("Shutting down...\n");
                    pthread_mutex_unlock(&(control->lock));
                    return;

                default:
                    printf("Error: Unknown command\n");
            }

            retries = 0; // Reset on successful execution
        } else {
            pthread_mutex_unlock(&(control->lock));
        }

        usleep(500000); // Sleep for 500ms
    }
}

void signal_handler(int sig) {
    if (sig == SIGINT) {
        printf("\nInterrupt received, shutting down the drone.\n");
        exit(EXIT_SUCCESS);
    }
}

int main() {
    DroneControl control;
    initialize_control(&control);

    signal(SIGINT, signal_handler);

    pthread_t command_thread;
    pthread_create(&command_thread, NULL, listen_for_commands, (void *)&control);
    
    execute_command(&control);

    pthread_join(command_thread, NULL);
    pthread_mutex_destroy(&(control.lock));
    
    return EXIT_SUCCESS;
}