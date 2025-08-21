//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: Cryptic
#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 200
#define MAX_RESERVATIONS 500
#define MAX_STAFF 50

typedef struct {
    int room_number;
    char guest_name[20];
    char check_in_date[20];
    char check_out_date[20];
} Reservation;

typedef struct {
    int employee_id;
    char name[20];
    char position[20];
    float salary;
} Staff;

Reservation reservations[MAX_RESERVATIONS];
Staff staff[MAX_STAFF];

int current_reservation_index = 0;
int current_staff_index = 0;

void add_reservation(Reservation reservation) {
    reservations[current_reservation_index] = reservation;
    current_reservation_index++;
}

void add_staff(Staff staff_member) {
    staff[current_staff_index] = staff_member;
    current_staff_index++;
}

void display_reservations() {
    printf("Reservations:\n");
    for (int i = 0; i < current_reservation_index; i++) {
        printf("Room Number: %d\nGuest Name: %s\nCheck-in Date: %s\nCheck-out Date: %s\n", reservations[i].room_number, reservations[i].guest_name, reservations[i].check_in_date, reservations[i].check_out_date);
    }
}

void display_staff() {
    printf("Staff:\n");
    for (int i = 0; i < current_staff_index; i++) {
        printf("Employee ID: %d\nName: %s\nPosition: %s\nSalary: $%.2f\n", staff[i].employee_id, staff[i].name, staff[i].position, staff[i].salary);
    }
}

int main() {
    Reservation reservation1 = {1, "John Smith", "01/01/2021", "01/07/2021"};
    Reservation reservation2 = {2, "Jane Doe", "02/14/2021", "02/21/2021"};
    add_reservation(reservation1);
    add_reservation(reservation2);

    Staff staff1 = {1, "John Smith", "Manager", 50000};
    Staff staff2 = {2, "Jane Doe", "Receptionist", 30000};
    add_staff(staff1);
    add_staff(staff2);

    display_reservations();
    display_staff();

    return 0;
}