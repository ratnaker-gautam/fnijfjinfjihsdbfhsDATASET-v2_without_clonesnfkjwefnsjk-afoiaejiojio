//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_USERS 5
#define BUFFER_SIZE 100

void calculate_subnet(const char *ip_address, const char *subnet_mask) {
    struct in_addr ip, mask, network;
    inet_pton(AF_INET, ip_address, &ip);
    inet_pton(AF_INET, subnet_mask, &mask);
    network.s_addr = ip.s_addr & mask.s_addr;

    char network_address[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &network, network_address, INET_ADDRSTRLEN);
    
    printf("IP Address: %s\n", ip_address);
    printf("Subnet Mask: %s\n", subnet_mask);
    printf("Network Address: %s\n", network_address);
}

void print_welcome_message() {
    printf("Welcome to the Multiplayer Subnet Calculator!\n");
    printf("You can calculate the subnet mask for up to %d users.\n", MAX_USERS);
    printf("Type your IP Address and Subnet Mask in the format.\n");
    printf("Example: 192.168.1.1 255.255.255.0\n");
}

int main() {
    char input_buffer[BUFFER_SIZE];
    char users[MAX_USERS][BUFFER_SIZE];
    int user_count = 0;

    print_welcome_message();

    while (user_count < MAX_USERS) {
        printf("\nUser %d, please enter your IP Address and Subnet Mask (or type 'exit' to quit): ", user_count + 1);
        fgets(input_buffer, BUFFER_SIZE, stdin);
        
        // Remove newline character from fgets
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        if (strcmp(input_buffer, "exit") == 0) {
            printf("Exiting...\n");
            break;
        }

        // Store the user input
        strncpy(users[user_count], input_buffer, BUFFER_SIZE);
        user_count++;

        // Split the input into IP and Mask
        char *ip_address = strtok(users[user_count - 1], " ");
        char *subnet_mask = strtok(NULL, " ");

        if (ip_address && subnet_mask) {
            calculate_subnet(ip_address, subnet_mask);
        } else {
            printf("Invalid input. Please enter in the format 'IP Subnet_Mask'.\n");
            user_count--; // Dismiss this user input
        }
    }

    printf("\nAll user inputs are processed. Thank you for using the subnet calculator!\n");
    return 0;
}