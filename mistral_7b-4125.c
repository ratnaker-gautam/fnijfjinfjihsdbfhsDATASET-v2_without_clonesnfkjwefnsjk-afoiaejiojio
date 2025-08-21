//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int room_number;
    int check_in_date;
    int check_out_date;
    float bill;
} Customer;

typedef struct {
    Customer customers[100];
    int num_customers;
} Hotel;

void add_customer(Hotel* hotel, const char* name, int room_number, int check_in_date, int check_out_date) {
    if (hotel->num_customers >= 100) {
        printf("Surprise! Our hotel is fully booked.\n");
        return;
    }

    strcpy(hotel->customers[hotel->num_customers].name, name);
    hotel->customers[hotel->num_customers].room_number = room_number;
    hotel->customers[hotel->num_customers].check_in_date = check_in_date;
    hotel->customers[hotel->num_customers].check_out_date = check_out_date;
    hotel->num_customers++;
}

void calculate_bill(Hotel* hotel, int index) {
    int days_stay = hotel->customers[index].check_out_date - hotel->customers[index].check_in_date + 1;
    hotel->customers[index].bill = 50.0 * days_stay;
}

void print_customer(const Customer* customer) {
    printf("Name: %s\n", customer->name);
    printf("Room number: %d\n", customer->room_number);
    printf("Check-in date: %d\n", customer->check_in_date);
    printf("Check-out date: %d\n", customer->check_out_date);
    printf("Bill: %.2f\n", customer->bill);
}

void print_hotel(const Hotel* hotel) {
    printf("Surprise! Here's the current state of our hotel:\n");
    for (int i = 0; i < hotel->num_customers; i++) {
        print_customer(&hotel->customers[i]);
        calculate_bill(hotel, i);
    }
}

int main() {
    Hotel hotel = {0};

    add_customer(&hotel, "John Doe", 1, 20221101, 20221105);
    add_customer(&hotel, "Jane Doe", 2, 20221107, 20221110);
    add_customer(&hotel, "Bob Smith", 3, 20221112, 20221115);

    print_hotel(&hotel);

    return 0;
}