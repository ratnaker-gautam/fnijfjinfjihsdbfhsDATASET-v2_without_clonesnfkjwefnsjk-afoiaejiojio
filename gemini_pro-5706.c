//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    // WHOA, SOCKET TIME!
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        printf("HOLY MOLY, CAN'T MAKE A SOCKET!\n");
        exit(1);
    }
    
    // LET'S SET UP THE SOCKET ADDRESS
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;
    
    // YIKES, BINDING TIME!
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        printf("HOLY COW, CAN'T BIND!\n");
        exit(1);
    }
    
    // GO INTO LISTENING MODE. 5 IS THE MAXIMUM NUMBER OF CONNECTIONS IN THE QUEUE
    if (listen(server_socket, 5) < 0) {
        printf("OMG, CAN'T LISTEN!\n");
        exit(1);
    }
    
    printf("WOW, WAITING FOR CONNECTIONS...\n");
    
    // TIME FOR THE CHAT LOOP
    while (1) {
        // ACCEPTING A CONNECTION, HOLY MOLY!
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            printf("EUREKA, CAN'T ACCEPT A CONNECTION!\n");
            exit(1);
        }
        
        // FORKING TIME, LET'S MULTIPLY!
        if (fork() == 0) {
            // CHILD PROCESS HERE
            
            // BUFFER FOR RECEIVING MESSAGES
            char message[512];
            
            while (1) {
                // WAITING FOR A MESSAGE
                int bytes_received = recv(client_socket, message, 512, 0);
                if (bytes_received <= 0) {
                    printf("OH NO, CONNECTION LOST!\n");
                    break;
                }
                
                // CONVERTING MESSAGE TO ALL CAPS
                for (int i = 0; i < bytes_received; i++) {
                    message[i] = toupper(message[i]);
                }
                
                // SENDING THE MESSAGE BACK
                send(client_socket, message, bytes_received, 0);
            }
            
            // CLOSING THE CONNECTION
            close(client_socket);
            exit(0);
        }
        
        // PARENT PROCESS HERE
        // CLOSING THE CONNECTION
        close(client_socket);
    }
    
    return 0;
}