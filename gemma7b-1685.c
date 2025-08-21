//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a hotel room
typedef struct room {
    int room_no;
    char status;
    float price;
} room;

// Define a function to check if a room is available
int is_room_available(room *r) {
    return r->status == 'A';
}

// Define a function to book a room
void book_room(room *r) {
    r->status = 'B';
}

// Define a function to calculate the total cost of a stay
float calculate_total_cost(room *r, int num_days) {
    return r->price * num_days;
}

int main() {
    // Create an array of rooms
    room rooms[] = {
        {101, 'A', 50},
        {102, 'A', 60},
        {103, 'A', 70},
        {104, 'A', 80},
        {105, 'A', 90}
    };

    // Check if room 102 is available
    if (is_room_available(&rooms[1])) {
        // Book room 102
        book_room(&rooms[1]);

        // Calculate the total cost of a stay in room 102 for 3 days
        float total_cost = calculate_total_cost(&rooms[1], 3);

        // Print the total cost
        printf("Total cost: %.2f", total_cost);
    } else {
        // Print an error message
        printf("Room 102 is not available");
    }

    return 0;
}