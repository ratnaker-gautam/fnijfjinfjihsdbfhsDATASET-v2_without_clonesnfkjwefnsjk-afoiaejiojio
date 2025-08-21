//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_USERS 10
#define MAX_REVIEWS 50

typedef struct {
    int roomNumber;
    int isBooked;
    char guestName[50];
    char review[256];
} Room;

typedef struct {
    char username[50];
    char password[20];
} User;

Room rooms[MAX_ROOMS];
User users[MAX_USERS];
int userCount = 0;

// Function prototypes
void initializeRooms();
void registerUser();
int loginUser();
void displayRooms();
void bookRoom(int userId);
void reviewRoom(int userId);
void displayReviews();

int main() {
    int choice, userId = -1;

    initializeRooms();

    while (1) {
        printf("\nWelcome to Hotel Management System\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                userId = loginUser();
                if (userId >= 0) {
                    while (1) {
                        printf("\n1. View Rooms\n2. Book Room\n3. Review Room\n4. View Reviews\n5. Logout\n");
                        printf("Enter your choice: ");
                        scanf("%d", &choice);

                        switch (choice) {
                            case 1:
                                displayRooms();
                                break;
                            case 2:
                                bookRoom(userId);
                                break;
                            case 3:
                                reviewRoom(userId);
                                break;
                            case 4:
                                displayReviews();
                                break;
                            case 5:
                                userId = -1; // Logout
                                break;
                            default:
                                printf("Invalid choice! Please try again.\n");
                        }
                        if (userId == -1) break;
                    }
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0; // Room is initially available
        strcpy(rooms[i].guestName, "");
        strcpy(rooms[i].review, "");
    }
}

void registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached!\n");
        return;
    }
    
    User newUser;

    printf("Enter username: ");
    scanf("%s", newUser.username);
    printf("Enter password: ");
    scanf("%s", newUser.password);

    users[userCount++] = newUser;

    printf("Registration successful!\n");
}

int loginUser() {
    char username[50], password[20];

    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            printf("Login successful!\n");
            return i; // Return user id
        }
    }

    printf("Invalid username or password!\n");
    return -1; // Indicate failed login
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked == 0) {
            printf("Room Number: %d is available.\n", rooms[i].roomNumber);
        }
    }
}

void bookRoom(int userId) {
    int roomNumber;

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber > 0 && roomNumber <= MAX_ROOMS && rooms[roomNumber - 1].isBooked == 0) {
        rooms[roomNumber - 1].isBooked = 1;
        printf("Enter your name: ");
        scanf("%s", rooms[roomNumber - 1].guestName);
        printf("Room %d has been booked successfully!\n", roomNumber);
    } else {
        printf("Room is either not available or invalid. Please try again.\n");
    }
}

void reviewRoom(int userId) {
    int roomNumber;

    printf("Enter room number to review: ");
    scanf("%d", &roomNumber);

    if (roomNumber > 0 && roomNumber <= MAX_ROOMS && rooms[roomNumber - 1].isBooked == 1) {
        printf("Enter your review: ");
        getchar(); // Consume newline
        fgets(rooms[roomNumber - 1].review, sizeof(rooms[roomNumber - 1].review), stdin);
        printf("Review submitted!\n");
    } else {
        printf("Invalid room number or not booked by you!\n");
    }
}

void displayReviews() {
    printf("\nRoom Reviews:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strlen(rooms[i].review) > 0) {
            printf("Room Number: %d\nReview: %s\n", rooms[i].roomNumber, rooms[i].review);
        }
    }
}