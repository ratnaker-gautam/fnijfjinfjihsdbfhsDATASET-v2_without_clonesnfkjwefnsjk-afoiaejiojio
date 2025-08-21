//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 1024

void surreal_success(const char *message) {
    printf("🌈 Success, the clouds have parted: %s\n", message);
}

void surreal_error(const char *message) {
    fprintf(stderr, "⚡ An electric banana appears: %s\n", message);
    exit(EXIT_FAILURE);
}

void dance_on_firewall() {
    printf("🦋 Dancing on the edge of the digital void...\n");
    sleep(1);
    printf("✨ A firewall blooms in the land of circuits.\n");
    sleep(1);
    printf("🌊 Waves of data crash against the strange shores.\n");
}

int surreal_firewall(int port) {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = { 0 };

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        surreal_error("Socket creation failed.");
    }
    
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        surreal_error("Setting socket options failed.");
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        surreal_error("Binding majestic shadows of the realm failed.");
    }
    
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        surreal_error("The orchestra of connections fell silent.");
    }
    
    surreal_success("The firewall has awoken, and the cosmos is at peace.");
    
    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            surreal_error("The door of opportunity closed suddenly.");
        }
        
        read(new_socket, buffer, sizeof(buffer));
        printf("🌌 \nReceived: %s\n", buffer);
        
        if (strstr(buffer, "BLOCK") != NULL) {
            printf("🚫 Blocked the wandering packet, forever lost in a labyrinth.\n");
        } else {
            printf("🕊️ The packet dances on the waves of acceptance.\n");
        }
        
        close(new_socket);
        dance_on_firewall();
    }
    
    return 0;
}

int main() {
    int port = 8080;
    printf("💡 Welcome to the mystical realm of the Surreal Firewall...\n");
    surreal_firewall(port);
    return 0;
}