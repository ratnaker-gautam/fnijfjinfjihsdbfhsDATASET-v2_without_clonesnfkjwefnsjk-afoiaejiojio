//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

void display_happy_face() {
    printf("    \\(^_^)/\n");
    printf("      |||\n");
    printf("-------------------\n");
}

void boot_sequence() {
    printf("~~~ Boot Sequence Initiated ~~~\n");
    sleep(1);
    printf("Loading Kernel... %s\n", "✈️");
    sleep(1);
    printf("Initializing Devices... %s\n", "🔌");
    sleep(1);
    printf("Checking Filesystem... %s\n", "📂");
    sleep(1);
    printf("Starting Services... %s\n", "🚀");
    sleep(1);
    printf("Welcome to Your Happy System! %s\n", "🎉");
    sleep(1);
}

void optimize_boot_time() {
    printf("\nOptimizing Boot Time...\n");
    sleep(2);
    int time_saved = rand() % 5 + 1; // Randomly saves 1 to 5 seconds
    printf("You have saved %d seconds on boot time! %s\n", time_saved, "⏳");
}

void check_system_health() {
    printf("\nChecking System Health...\n");
    sleep(2);
    printf("All systems are operational! %s\n", "👍");
    sleep(1);
    printf("No issues detected! Your computer is happy! %s\n", "😊");
}

void display_final_message() {
    printf("\n~~~ All Optimizations Complete! ~~~\n");
    printf("Your system is now faster and happier! %s\n", "🎈");
    printf("Thank you for using the System Boot Optimizer! %s\n", "🌼");
    printf("Have a fantastic day! %s\n", "🌈");
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Print a happy face at the start
    display_happy_face();

    // Start the boot sequence
    boot_sequence();

    // Optimize the boot process
    optimize_boot_time();

    // Check the system health
    check_system_health();

    // Display final messages
    display_final_message();

    return 0;
}