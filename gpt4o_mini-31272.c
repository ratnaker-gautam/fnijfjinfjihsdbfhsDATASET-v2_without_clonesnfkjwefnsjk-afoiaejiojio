//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_ROOMS 10

typedef struct {
    int room_number;
    int available;
    char customer_name[50];
} Room;

Room rooms[MAX_ROOMS];
pthread_mutex_t lock;

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].available = 1;
        strcpy(rooms[i].customer_name, "");
    }
}

void *book_room(void *arg) {
    char *customer_name = (char *)arg;
    pthread_mutex_lock(&lock);
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].available) {
            rooms[i].available = 0;
            strcpy(rooms[i].customer_name, customer_name);
            printf("Room %d booked by %s\n", rooms[i].room_number, customer_name);
            pthread_mutex_unlock(&lock);
            return NULL;
        }
    }
    
    printf("No rooms available for %s\n", customer_name);
    pthread_mutex_unlock(&lock);
    return NULL;
}

void *check_out_room(void *arg) {
    char *customer_name = (char *)arg;
    pthread_mutex_lock(&lock);
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].available && strcmp(rooms[i].customer_name, customer_name) == 0) {
            rooms[i].available = 1;
            printf("Room %d checked out by %s\n", rooms[i].room_number, customer_name);
            strcpy(rooms[i].customer_name, "");
            pthread_mutex_unlock(&lock);
            return NULL;
        }
    }
    
    printf("%s has no room to check out\n", customer_name);
    pthread_mutex_unlock(&lock);
    return NULL;
}

void *view_rooms(void *arg) {
    pthread_mutex_lock(&lock);
    printf("Current Room Status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s\n", rooms[i].room_number, rooms[i].available ? "Available" : "Booked");
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main() {
    initialize_rooms();
    pthread_t threads[20];
    pthread_mutex_init(&lock, NULL);

    // Simulating different customers
    char *customer_names[] = {
        "Alice", "Bob", "Charlie", "David", "Ella",
        "Frank", "Grace", "Hannah", "Isaac", "Jack",
        "Kelly", "Liam", "Mia", "Noah", "Olivia",
        "Paul", "Quinn", "Ryan", "Sophia", "Tom"
    };

    for (int i = 0; i < 20; i++) {
        if (i < 10) { // First 10 customers to book rooms
            pthread_create(&threads[i], NULL, book_room, customer_names[i]);
        } else { // Next 10 customers will view rooms and check-out
            if (i % 2 == 0) {
                pthread_create(&threads[i], NULL, view_rooms, NULL);
            } else {
                pthread_create(&threads[i], NULL, check_out_room, customer_names[i - 1]);
            }
        }
    }

    for (int i = 0; i < 20; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}