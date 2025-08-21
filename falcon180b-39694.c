//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_GUESTS 100
#define MAX_BOOKINGS 200
#define MAX_STAFF 50

typedef struct {
    int room_number;
    char guest_name[50];
    char guest_address[100];
    char guest_phone_number[15];
    int booking_days;
    int total_cost;
    int payment_status;
} Booking;

typedef struct {
    char name[50];
    char address[100];
    char phone_number[15];
    int salary;
} Staff;

typedef struct {
    char name[50];
    char address[100];
    char phone_number[15];
    int booking_id;
    int room_number;
    int booking_days;
    int total_cost;
    int payment_status;
} Guest;

int main() {
    FILE *fp;
    fp = fopen("hotel.txt", "r+b");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    char ch;
    while ((ch = fgetc(fp))!= EOF) {
        if (ch == '\n') {
            printf("\n");
        } else {
            printf("%c", ch);
        }
    }

    fclose(fp);
    return 0;
}