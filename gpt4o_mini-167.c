//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUF_SIZE 1024

// Function to handle error messages
void handleError(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function to check if the IP address is valid
int isValidIP(const char *ipAddress) {
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, ipAddress, &(sa.sin_addr));
    return result != 0;
}

// Firewall rule structure
typedef struct {
    char ipAddress[INET_ADDRSTRLEN];
    int action; // 1: allow, 0: deny
} FirewallRule;

// Firewall structure
typedef struct {
    FirewallRule rules[10];
    int ruleCount;
} Firewall;

// Function to initialize the firewall
void initFirewall(Firewall *fw) {
    fw->ruleCount = 0;
}

// Function to add a rule to the firewall
void addRule(Firewall *fw, const char *ipAddress, int action) {
    if (fw->ruleCount < 10 && isValidIP(ipAddress)) {
        strcpy(fw->rules[fw->ruleCount].ipAddress, ipAddress);
        fw->rules[fw->ruleCount].action = action;
        fw->ruleCount++;
    } else {
        printf("Failed to add rule: Invalid IP or full rule set\n");
    }
}

// Function to process incoming connections
void processConnection(int newSocket, Firewall *fw) {
    char buffer[BUF_SIZE] = {0};
    
    // Read from the socket
    read(newSocket, buffer, BUF_SIZE);
    
    // Extracting the sender's IP address
    char *ipAddress = strtok(buffer, " ");
    if (ipAddress) {
        printf("Connection request from: %s\n", ipAddress);
        
        // Check against firewall rules
        int allowed = 0;
        for (int i = 0; i < fw->ruleCount; i++) {
            if (strcmp(fw->rules[i].ipAddress, ipAddress) == 0) {
                allowed = fw->rules[i].action;
                break;
            }
        }
        
        if (allowed) {
            printf("Connection allowed\n");
            send(newSocket, "Welcome to the server!\n", 24, 0);
        } else {
            printf("Connection denied\n");
            send(newSocket, "Access Denied\n", 15, 0);
        }
    }
    close(newSocket);
}

// Main function to run the firewall server
int main() {
    int server_fd, newSocket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    Firewall fw;
    
    // Initialize the firewall
    initFirewall(&fw);
    
    // Add firewall rules
    addRule(&fw, "192.168.1.10", 1); // Allow
    addRule(&fw, "192.168.1.20", 0); // Deny
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        handleError("Socket failed");
    
    // Set up the address struct
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Any incoming address
    address.sin_port = htons(PORT); // Port number
    
    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        handleError("Bind failed");
    
    if (listen(server_fd, 3) < 0)
        handleError("Listen failed");
    
    printf("Firewall server is running...\n");
    
    // Main loop to accept incoming connections
    while (1) {
        // Accept a connection
        if ((newSocket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0)
            handleError("Accept failed");
        
        // Process the connection
        processConnection(newSocket, &fw);
    }
    
    return 0;
}