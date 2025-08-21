//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 100

typedef struct {
    int room_number;
    int is_booked;
    char guest_name[50];
} Room;

Room rooms[MAX_ROOMS];
sem_t mutex;

void* book_room(void* arg) {
    char* guest_name = (char*)arg;
    sem_wait(&mutex);
    
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_booked) {
            rooms[i].is_booked = 1;
            strcpy(rooms[i].guest_name, guest_name);
            printf("Room %d has been booked by %s.\n", rooms[i].room_number, guest_name);
            break;
        }
    }
    
    sem_post(&mutex);
    return NULL;
}

void* checkout_room(void* arg) {
    int room_number = *(int*)arg;
    sem_wait(&mutex);
    
    if (rooms[room_number].is_booked) {
        printf("Checking out %s from room %d.\n", rooms[room_number].guest_name, room_number);
        rooms[room_number].is_booked = 0;
        strcpy(rooms[room_number].guest_name, "");
    } else {
        printf("Room %d is already vacant.\n", room_number);
    }
    
    sem_post(&mutex);
    return NULL;
}

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i;
        rooms[i].is_booked = 0;
        strcpy(rooms[i].guest_name, "");
    }
}

void view_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].is_booked) {
            printf("Room %d: Booked by %s\n", rooms[i].room_number, rooms[i].guest_name);
        } else {
            printf("Room %d: Vacant\n", rooms[i].room_number);
        }
    }
}

int main() {
    pthread_t threads[MAX_GUESTS];
    sem_init(&mutex, 0, 1);
    initialize_rooms();

    char command[50];
    char guest_name[50];
    int room_number;

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Book Room\n");
        printf("2. Checkout Room\n");
        printf("3. View Rooms\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        fgets(command, 50, stdin);
        
        if (strcmp(command, "1\n") == 0) {
            printf("Enter guest name: ");
            fgets(guest_name, 50, stdin);
            guest_name[strcspn(guest_name, "\n")] = 0; // Remove newline

            // Create a new thread to book room
            pthread_create(&threads[0], NULL, book_room, (void*)guest_name);
            pthread_join(threads[0], NULL);
        } else if (strcmp(command, "2\n") == 0) {
            printf("Enter room number (0-%d): ", MAX_ROOMS - 1);
            scanf("%d", &room_number);
            getchar(); // to consume leftover newline
            
            if (room_number >= 0 && room_number < MAX_ROOMS) {
                pthread_create(&threads[0], NULL, checkout_room, (void*)&room_number);
                pthread_join(threads[0], NULL);
            } else {
                printf("Invalid room number.\n");
            }
        } else if (strcmp(command, "3\n") == 0) {
            view_rooms();
        } else if (strcmp(command, "4\n") == 0) {
            break;
        } else {
            printf("Invalid option, please try again.\n");
        }
    }

    sem_destroy(&mutex);
    return 0;
}