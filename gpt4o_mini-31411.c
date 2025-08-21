//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Cyberpunk
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>

// Defining light colors
#define RED    "\033[31mRED\033[0m"
#define GREEN  "\033[32mGREEN\033[0m"
#define YELLOW "\033[33mYELLOW\033[0m"
#define RESET  "\033[0m"

// Functions to control traffic lights
void *traffic_light_controller(void *arg);
void display_welcome_message();
void digital_clock();

int main() {
    pthread_t traffic_thread;
    display_welcome_message();

    // Create the traffic light controller thread
    if (pthread_create(&traffic_thread, NULL, traffic_light_controller, NULL) != 0) {
        perror("Failed to create thread");
        return 1;
    }

    // Start the digital clock in the main thread
    digital_clock();

    // Wait for the traffic thread to finish (it won't in this infinite loop)
    pthread_join(traffic_thread, NULL);

    return 0;
}

void *traffic_light_controller(void *arg) {
    while (1) {
        // Green Light Phase
        printf("\r%s   \033[38;5;82m  🚦   \033[0m", GREEN);
        fflush(stdout);
        sleep(5); // Green for 5 seconds

        // Yellow Light Phase
        printf("\r%s   \033[38;5;226m  🚦   \033[0m", YELLOW);
        fflush(stdout);
        sleep(2); // Yellow for 2 seconds

        // Red Light Phase
        printf("\r%s   \033[38;5;1m  🚦   \033[0m", RED);
        fflush(stdout);
        sleep(5); // Red for 5 seconds
    }
    return NULL;
}

void display_welcome_message() {
    printf("\n\n");
    printf(RESET);
    printf("-----Welcome to the Neon District Traffic Control-----\n");
    printf("In this sprawling metropolis of steel and neon,\n");
    printf("We control the flow of life and machinery.\n");
    printf("May the lights guide you through the shadows.\n");
    printf("--------------------------------------------------\n\n");
}

void digital_clock() {
    char time_buffer[10];
    while (1) {
        time_t now = time(NULL);
        struct tm *tm_info = localtime(&now);
        strftime(time_buffer, sizeof(time_buffer), "%H:%M:%S", tm_info);
        
        printf("\r🕰️  Current Time: %s     ", time_buffer);
        fflush(stdout);
        sleep(1);
    }
}