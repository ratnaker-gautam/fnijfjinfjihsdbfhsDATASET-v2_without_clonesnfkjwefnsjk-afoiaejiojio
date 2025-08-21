//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    char title[MAX_LEN];
    int day;
    int month;
    int year;
    int start_time;
    int end_time;
    int duration;
} Appointment;

typedef struct {
    Appointment appt[10];
    int num_appts;
} AppointmentBook;

void schedule_appointment(AppointmentBook *book, int num, char name[MAX_LEN], char title[MAX_LEN], int day, int month, int year, int start_time, int end_time, int duration) {
    if (num < 0 || num > book->num_appts) {
        printf("Error: Invalid appointment number\n");
        return;
    }
    
    if (strlen(name) > MAX_LEN - 1 || strlen(title) > MAX_LEN - 1) {
        printf("Error: Name or title is too long\n");
        return;
    }
    
    strncpy(book->appt[num].name, name, MAX_LEN - 1);
    strncpy(book->appt[num].title, title, MAX_LEN - 1);
    book->appt[num].day = day;
    book->appt[num].month = month;
    book->appt[num].year = year;
    book->appt[num].start_time = start_time;
    book->appt[num].end_time = end_time;
    book->appt[num].duration = duration;
    book->num_appts++;
}

void print_appointments(AppointmentBook *book) {
    printf("Appointments:\n");
    for (int i = 0; i < book->num_appts; i++) {
        printf("Name: %s\tTitle: %s\tDay: %d\tMonth: %d\tYear: %d\tStart Time: %d\tEnd Time: %d\tDuration: %d\n",
               book->appt[i].name, book->appt[i].title, book->appt[i].day, book->appt[i].month, book->appt[i].year, book->appt[i].start_time, book->appt[i].end_time, book->appt[i].duration);
    }
}

int main() {
    AppointmentBook book;
    book.num_appts = 0;
    
    schedule_appointment(&book, 0, "Sir Roger", "Archery Practice", 5, 9, 1234, 9, 11, 60);
    schedule_appointment(&book, 1, "Lady Jane", "Knitting Club", 4, 8, 1234, 15, 17, 60);
    
    print_appointments(&book);
    
    return 0;
}