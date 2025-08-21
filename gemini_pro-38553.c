//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>
#include <sys/stat.h>

// Define the message queue key
#define MSG_KEY 1234

// Define the message structure
typedef struct {
    long mtype;
    char mtext[1024];
} message_t;

// Define the shared memory key
#define SHM_KEY 1235

// Define the shared memory size
#define SHM_SIZE 1024

// Define the maximum number of clients
#define MAX_CLIENTS 10

// Define the server port
#define PORT 8080

// Function to handle client connections
void handle_client(int sockfd) {
    // Receive the message from the client
    char buffer[1024];
    recv(sockfd, buffer, sizeof(buffer), 0);

    // Print the message to the server console
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    char response[] = "Hello from the server!";
    send(sockfd, response, sizeof(response), 0);

    // Close the client socket
    close(sockfd);
}

// Function to create a shared memory segment
int create_shared_memory() {
    // Get the shared memory key
    key_t key = SHM_KEY;

    // Create the shared memory segment
    int shmid = shmget(key, SHM_SIZE, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    if (shmid == -1) {
        perror("shmget");
        return -1;
    }

    // Return the shared memory ID
    return shmid;
}

// Function to attach to a shared memory segment
void* attach_shared_memory(int shmid) {
    // Attach to the shared memory segment
    void* shm = shmat(shmid, NULL, 0);
    if (shm == (void*)-1) {
        perror("shmat");
        return NULL;
    }

    // Return the shared memory pointer
    return shm;
}

// Function to detach from a shared memory segment
void detach_shared_memory(void* shm) {
    // Detach from the shared memory segment
    shmdt(shm);
}

// Function to destroy a shared memory segment
void destroy_shared_memory(int shmid) {
    // Destroy the shared memory segment
    shmctl(shmid, IPC_RMID, NULL);
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the socket to the server port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Create a shared memory segment
    int shmid = create_shared_memory();
    if (shmid == -1) {
        return EXIT_FAILURE;
    }

    // Attach to the shared memory segment
    void* shm = attach_shared_memory(shmid);
    if (shm == NULL) {
        return EXIT_FAILURE;
    }

    // Create a message queue
    int msgid = msgget(MSG_KEY, IPC_CREAT | IPC_EXCL | S_IRUSR | S_IWUSR);
    if (msgid == -1) {
        perror("msgget");
        return EXIT_FAILURE;
    }

    // Handle client connections in a loop
    while (1) {
        // Accept an incoming connection
        int newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd == -1) {
            perror("accept");
            continue;
        }

        // Create a child process to handle the client connection
        if (!fork()) {
            // Close the server socket in the child process
            close(sockfd);

            // Handle the client connection
            handle_client(newsockfd);

            // Exit the child process
            exit(EXIT_SUCCESS);
        }

        // Close the new socket in the parent process
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);

    // Detach from the shared memory segment
    detach_shared_memory(shm);

    // Destroy the shared memory segment
    destroy_shared_memory(shmid);

    // Remove the message queue
    msgctl(msgid, IPC_RMID, NULL);

    return EXIT_SUCCESS;
}