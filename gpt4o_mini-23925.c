//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

// Structure to hold our romantic networking details
struct LoveConnection {
    char ip[16];
    char subnetMask[16];
    char networkAddress[16];
    char broadcastAddress[16];
};

// Function to calculate network address
void calculateNetworkAddress(struct LoveConnection *connection) {
    struct sockaddr_in ip_addr, mask_addr;
    inet_pton(AF_INET, connection->ip, &(ip_addr.sin_addr));
    inet_pton(AF_INET, connection->subnetMask, &(mask_addr.sin_addr));

    // Calculate the network address
    ip_addr.sin_addr.s_addr &= mask_addr.sin_addr.s_addr;
    inet_ntop(AF_INET, &(ip_addr.sin_addr), connection->networkAddress, INET_ADDRSTRLEN);
}

// Function to calculate broadcast address
void calculateBroadcastAddress(struct LoveConnection *connection) {
    struct sockaddr_in ip_addr, mask_addr;
    inet_pton(AF_INET, connection->ip, &(ip_addr.sin_addr));
    inet_pton(AF_INET, connection->subnetMask, &(mask_addr.sin_addr));

    // Calculate the broadcast address
    ip_addr.sin_addr.s_addr |= ~mask_addr.sin_addr.s_addr;
    inet_ntop(AF_INET, &(ip_addr.sin_addr), connection->broadcastAddress, INET_ADDRSTRLEN);
}

// Function to display the love connection details
void displayLoveConnection(struct LoveConnection connection) {
    printf("In the tender realm of networks...\n");
    printf("Your Heart's IP Address: %s\n", connection.ip);
    printf("Your Subnet Mask of Affection: %s\n", connection.subnetMask);
    printf("Our Soulful Network Address: %s\n", connection.networkAddress);
    printf("The Broadcast of Our Love: %s\n", connection.broadcastAddress);
    printf("\nTogether, may our paths always align in the vast skies of connectivity.\n");
}

int main() {
    struct LoveConnection connection;

    // Welcome note
    printf("Welcome to the Romantic Subnet Calculator!\n");
    printf("Let us find the connection of our hearts...\n\n");

    // Getting input from users
    printf("Please share your Heart's IP Address (e.g., 192.168.1.1): ");
    fgets(connection.ip, sizeof(connection.ip), stdin);
    connection.ip[strcspn(connection.ip, "\n")] = 0;  // Remove the newline character

    printf("Please share your Subnet Mask of Affection (e.g., 255.255.255.0): ");
    fgets(connection.subnetMask, sizeof(connection.subnetMask), stdin);
    connection.subnetMask[strcspn(connection.subnetMask, "\n")] = 0;  // Remove the newline character

    // Calculate network and broadcast addresses
    calculateNetworkAddress(&connection);
    calculateBroadcastAddress(&connection);

    // Display the details of our romantic connection
    displayLoveConnection(connection);

    // Ending note
    printf("\nThank you for allowing me to connect with you on this digital journey.\n");
    printf("May our packets of love always reach their destination!\n");

    return 0;
}