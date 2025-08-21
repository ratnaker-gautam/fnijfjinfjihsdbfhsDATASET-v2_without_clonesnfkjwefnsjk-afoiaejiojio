//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

// The Wise Counsel of the Server
void server_wizardry(int server_socket) {
    // Greetings from the server's tower!
    printf("Hark! A brave adventurer has approached!\n");

    // Prepare the sacred circle (socket) for communication.
    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);

    // We patiently await the client's arrival.
    client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_address_length);

    // A mystical message from the client!
    char client_message[1024];

    // With grace and wisdom, we listen to the client's tale.
    recv(client_socket, client_message, sizeof(client_message), 0);

    // Echoes of the client's words resonate within the server.
    printf("The adventurer whispers, '%s'\n", client_message);

    // Our response, a beacon of knowledge and guidance.
    char server_message[1024] = "Greetings, weary traveler! May your quest be fruitful.";

    // We send our blessings to the client through the cosmic void.
    send(client_socket, server_message, strlen(server_message), 0);

    // Farewell, brave adventurer! May your path be illuminated.
    close(client_socket);
}

// The Daring Deeds of the Client
void client_adventure(char* server_ip, int server_port) {
    // A valiant client sets forth on a new journey.
    printf("A daring adventurer embarks on a quest to the Server's Tower!\n");

    // The client knocks on the door of the server's castle.
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(server_port);
    inet_pton(AF_INET, server_ip, &server_address.sin_addr);

    // Connecting to the wise server...
    connect(client_socket, (struct sockaddr*)&server_address, sizeof(server_address));

    // The client confidently announces its arrival.
    char client_message[1024] = "I seek the wisdom of the Server Oracle.";

    // The client's plea echoes through the castle.
    send(client_socket, client_message, strlen(client_message), 0);

    // Patiently, the client awaits the server's response.
    char server_message[1024];
    recv(client_socket, server_message, sizeof(server_message), 0);

    // Behold, the server's wisdom!
    printf("The Server Oracle proclaims, '%s'\n", server_message);

    // The client's quest ends with newfound knowledge.
    close(client_socket);
}

// The Grand Finale
int main() {
    // The radiant server awaits its seekers.
    int server_port = 8888;
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(server_port);
    server_address.sin_addr.s_addr = INADDR_ANY;
    bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address));
    listen(server_socket, 5);

    // The client embarks on its adventure.
    char server_ip[] = "127.0.0.1";
    client_adventure(server_ip, server_port);

    // The server continues to listen for new adventurers.
    while (1) {
        server_wizardry(server_socket);
    }

    return 0;
}