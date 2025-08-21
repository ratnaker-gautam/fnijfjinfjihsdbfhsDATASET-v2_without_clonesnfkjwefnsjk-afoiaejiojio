//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080
#define BUF_SIZE 1024
#define MAX_RULES 10

typedef struct {
    char direction[10];
    char ip[16];
} Rule;

Rule firewall_rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *direction, const char *ip) {
    if(rule_count < MAX_RULES) {
        snprintf(firewall_rules[rule_count].direction, 10, "%s", direction);
        snprintf(firewall_rules[rule_count].ip, 16, "%s", ip);
        rule_count++;
    } else {
        printf("Rule limit reached!\n");
    }
}

int check_rule(const char *direction, const char *ip) {
    for(int i = 0; i < rule_count; i++) {
        if(strcmp(firewall_rules[i].direction, direction) == 0 && 
           strcmp(firewall_rules[i].ip, ip) == 0) {
            return 1; // Rule matched
        }
    }
    return 0; // No match found
}

void handle_request(int client_fd) {
    char buffer[BUF_SIZE];
    int bytes_read = read(client_fd, buffer, BUF_SIZE);
    if(bytes_read > 0) {
        buffer[bytes_read] = '\0'; 
        char *direction = strtok(buffer, " ");
        char *ip = strtok(NULL, " ");
        
        if(direction && ip) {
            if(check_rule(direction, ip)) {
                printf("Blocked: %s from %s\n", direction, ip);
                close(client_fd);
            } else {
                printf("Allowed: %s from %s\n", direction, ip);
                write(client_fd, "Allowed\n", 8);
                close(client_fd);
            }
        } else {
            printf("Invalid request format.\n");
            close(client_fd);
        }
    }
}

int main() {
    // Sample rules
    add_rule("INCOMING", "192.168.1.1");
    add_rule("OUTGOING", "10.0.0.5");
    
    int server_fd, client_fd;
    struct sockaddr_in address; 
    int opt = 1; 
    int addrlen = sizeof(address); 

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET; 
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(PORT); 

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Firewall running on port %d\n", PORT);

    while(1) {
        if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        handle_request(client_fd);
    }

    return 0;
}