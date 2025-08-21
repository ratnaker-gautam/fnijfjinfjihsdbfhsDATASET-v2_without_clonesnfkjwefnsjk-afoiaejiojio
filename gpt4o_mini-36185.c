//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_USERS 5
#define QR_CODE_DATA_LENGTH 256

// Structure to hold user data
typedef struct {
    int user_id;
    char data[QR_CODE_DATA_LENGTH];
} UserData;

// Function prototypes
void* user_input(void* arg);
void generate_qr_code(const char* data, const char* filename);
void save_qr_code_to_file(const char* filename);

// Mutex for thread synchronization
pthread_mutex_t lock;

int main() {
    pthread_t threads[MAX_USERS];
    UserData users[MAX_USERS];

    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < MAX_USERS; i++) {
        users[i].user_id = i + 1;  // User 1 to MAX_USERS
        pthread_create(&threads[i], NULL, user_input, &users[i]);
    }

    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up the mutex
    pthread_mutex_destroy(&lock);
    
    printf("All QR codes generated successfully!\n");
    return 0;
}

void* user_input(void* arg) {
    UserData* user = (UserData*)arg;

    // Get user input
    printf("User %d, please enter data to encode (max %d chars): ", user->user_id, QR_CODE_DATA_LENGTH);
    fgets(user->data, sizeof(user->data), stdin);
    
    // Remove newline character if present
    size_t len = strlen(user->data);
    if (len > 0 && user->data[len - 1] == '\n') {
        user->data[len - 1] = '\0';
    }

    // Generate QR code
    pthread_mutex_lock(&lock);  // Lock for thread safety
    char filename[30];
    snprintf(filename, sizeof(filename), "user_%d_qrcode.png", user->user_id);
    generate_qr_code(user->data, filename);
    pthread_mutex_unlock(&lock);  // Unlock

    return NULL;
}

void generate_qr_code(const char* data, const char* filename) {
    // Placeholder for generating a QR code.
    printf("Generating QR code for: %s\n", data);
    
    // Simulating saving to a file
    save_qr_code_to_file(filename);
}

void save_qr_code_to_file(const char* filename) {
    // This function simulates saving a QR code to a file.
    printf("QR code saved as %s\n", filename);
}