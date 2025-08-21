//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>

// Function to create a lovely ping command
void create_ping_command(const char *target, char *command_buffer) {
    snprintf(command_buffer, 256, "ping -c 4 %s", target);
}

// Function to execute the ping command
void execute_ping_command(const char *command) {
    printf("\n🌈 Executing the command: %s 🌈\n", command);
    printf("📡 Pinging... 📡\n");

    // Open a pipe to the ping command
    FILE *ping_result = popen(command, "r");
    if (ping_result == NULL) {
        perror("Failed to run ping command");
        exit(1);
    }

    // Print the output of the ping command
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), ping_result) != NULL) {
        printf("%s", buffer);
    }

    // Close the pipe
    pclose(ping_result);
}

// Main function
int main() {
    char target[100];
    char command[256];

    // Welcome message
    printf("🎉 Welcome to the Happy Network Ping Test! 🎉\n");
    printf("Please enter the IP address or hostname you want to ping: ");
    
    // Get the user input
    fgets(target, sizeof(target), stdin);
    target[strcspn(target, "\n")] = 0; // Remove the trailing newline character

    // Create a friendly ping command
    create_ping_command(target, command);

    // Execute the ping command with a sprinkle of joy!
    execute_ping_command(command);

    // Farewell message
    printf("🎊 Thank you for using our Happy Network Ping Test! 🎊\n");
    printf("Come back anytime for more joyful pings! 😊\n");

    return 0;
}