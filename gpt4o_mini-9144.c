//GPT-4o-mini DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PASSWORDS 100
#define MAX_LENGTH 30

typedef struct {
    char passwords[MAX_PASSWORDS][MAX_LENGTH];
    int count;
    pthread_mutex_t mutex;
} PasswordManager;

PasswordManager pm;

void* add_password(void* arg) {
    char* new_password = (char*)arg;

    pthread_mutex_lock(&pm.mutex);
    if (pm.count < MAX_PASSWORDS) {
        strncpy(pm.passwords[pm.count], new_password, MAX_LENGTH);
        pm.count++;
        printf("Password added: %s\n", new_password);
    } else {
        printf("Password Manager is full, cannot add: %s\n", new_password);
    }
    pthread_mutex_unlock(&pm.mutex);

    return NULL;
}

void* display_passwords(void* arg) {
    pthread_mutex_lock(&pm.mutex);
    printf("Stored Passwords:\n");
    
    for (int i = 0; i < pm.count; i++) {
        printf("%d: %s\n", i + 1, pm.passwords[i]);
    }
    
    pthread_mutex_unlock(&pm.mutex);
    
    return NULL;
}

void* remove_password(void* arg) {
    int index = *(int*)arg;

    pthread_mutex_lock(&pm.mutex);
    if (index >= 0 && index < pm.count) {
        printf("Removing password: %s\n", pm.passwords[index]);
        for (int i = index; i < pm.count - 1; i++) {
            strcpy(pm.passwords[i], pm.passwords[i + 1]);
        }
        pm.count--;
    } else {
        printf("Invalid index for removal: %d\n", index);
    }
    pthread_mutex_unlock(&pm.mutex);

    return NULL;
}

int main() {
    pthread_t threads[5];
    int idx;

    // Initialize Password Manager
    pm.count = 0;
    pthread_mutex_init(&pm.mutex, NULL);

    // Add some passwords
    char* passwords_to_add[] = {
        "pass123",
        "helloWorld",
        "securePassword",
        "12345",
        "mY$ecret"
    };

    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, add_password, (void*)passwords_to_add[i]);
        sleep(1); // Just to mimic a real scenario
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_create(&threads[0], NULL, display_passwords, NULL);
    pthread_join(threads[0], NULL);

    // Remove the second password
    int to_remove = 1; // 0-based index for "helloWorld"
    pthread_create(&threads[0], NULL, remove_password, (void*)&to_remove);
    pthread_join(threads[0], NULL);

    pthread_create(&threads[1], NULL, display_passwords, NULL);
    pthread_join(threads[1], NULL);

    // Cleanup
    pthread_mutex_destroy(&pm.mutex);

    return 0;
}