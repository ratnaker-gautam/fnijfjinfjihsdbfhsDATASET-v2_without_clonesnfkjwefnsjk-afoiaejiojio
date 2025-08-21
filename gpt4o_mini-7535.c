//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep() function
#include <signal.h>

volatile sig_atomic_t stop_signal = 0;

void handle_sigint(int sig) {
    stop_signal = 1;
}

void display_light(const char *light_color) {
    system("clear"); // Clear the console
    printf("Traffic Light Simulation\n");
    printf("-------------------------\n");
    
    if (light_color == "RED") {
        printf("          [ RED ]\n");
        printf("           STOP\n");
    } else if (light_color == "YELLOW") {
        printf("        [ YELLOW ]\n");
        printf("  GET READY TO STOP\n");
    } else if (light_color == "GREEN") {
        printf("         [ GREEN ]\n");
        printf("          GO!\n");
    }
    
    printf("-------------------------\n");
}

void red_light() {
    display_light("RED");
    sleep(5); // Red light for 5 seconds
}

void yellow_light() {
    display_light("YELLOW");
    sleep(2); // Yellow light for 2 seconds
}

void green_light() {
    display_light("GREEN");
    sleep(5); // Green light for 5 seconds
}

void traffic_light_cycle() {
    while (!stop_signal) {
        red_light();
        if (stop_signal) break; // Check for signal to stop

        green_light();
        if (stop_signal) break; // Check for signal to stop

        yellow_light();
        if (stop_signal) break; // Check for signal to stop
    }
}

int main() {
    signal(SIGINT, handle_sigint); // Handle Ctrl+C gracefully

    printf("Starting Traffic Light Controller...\n");
    
    traffic_light_cycle();

    printf("Traffic Light Controller stopped.\n");
    return 0;
}