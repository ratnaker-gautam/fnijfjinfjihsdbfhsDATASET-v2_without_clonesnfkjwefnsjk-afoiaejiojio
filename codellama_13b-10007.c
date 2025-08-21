//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures for storing appointment details
typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    int appointment_time;
} Appointment;

typedef struct {
    int id;
    Appointment appointment;
} AppointmentList;

// Function to add an appointment to the list
void add_appointment(AppointmentList *list, Appointment appointment) {
    list->id++;
    list->appointment = appointment;
}

// Function to remove an appointment from the list
void remove_appointment(AppointmentList *list, int id) {
    for (int i = 0; i < list->id; i++) {
        if (list[i].id == id) {
            list[i] = list[list->id - 1];
            list->id--;
            break;
        }
    }
}

// Function to search for an appointment by name
Appointment *search_appointment_by_name(AppointmentList *list, char *name) {
    for (int i = 0; i < list->id; i++) {
        if (strcmp(list[i].appointment.name, name) == 0) {
            return &list[i].appointment;
        }
    }
    return NULL;
}

// Function to search for an appointment by email
Appointment *search_appointment_by_email(AppointmentList *list, char *email) {
    for (int i = 0; i < list->id; i++) {
        if (strcmp(list[i].appointment.email, email) == 0) {
            return &list[i].appointment;
        }
    }
    return NULL;
}

// Function to search for an appointment by phone number
Appointment *search_appointment_by_phone(AppointmentList *list, char *phone) {
    for (int i = 0; i < list->id; i++) {
        if (strcmp(list[i].appointment.phone, phone) == 0) {
            return &list[i].appointment;
        }
    }
    return NULL;
}

// Function to search for an appointment by appointment time
Appointment *search_appointment_by_time(AppointmentList *list, int time) {
    for (int i = 0; i < list->id; i++) {
        if (list[i].appointment.appointment_time == time) {
            return &list[i].appointment;
        }
    }
    return NULL;
}

// Function to print the appointment list
void print_appointment_list(AppointmentList *list) {
    for (int i = 0; i < list->id; i++) {
        printf("ID: %d\n", list[i].id);
        printf("Name: %s\n", list[i].appointment.name);
        printf("Email: %s\n", list[i].appointment.email);
        printf("Phone: %s\n", list[i].appointment.phone);
        printf("Appointment Time: %d\n\n", list[i].appointment.appointment_time);
    }
}

int main() {
    AppointmentList list;
    list.id = 0;

    // Add some appointments to the list
    Appointment appointment1;
    strcpy(appointment1.name, "John Doe");
    strcpy(appointment1.email, "johndoe@example.com");
    strcpy(appointment1.phone, "555-1234");
    appointment1.appointment_time = 1000;
    add_appointment(&list, appointment1);

    Appointment appointment2;
    strcpy(appointment2.name, "Jane Doe");
    strcpy(appointment2.email, "janedoe@example.com");
    strcpy(appointment2.phone, "555-5678");
    appointment2.appointment_time = 1100;
    add_appointment(&list, appointment2);

    // Remove an appointment from the list
    remove_appointment(&list, 1);

    // Search for an appointment by name
    Appointment *appointment = search_appointment_by_name(&list, "Jane Doe");
    if (appointment != NULL) {
        printf("Found appointment: %s\n", appointment->name);
    } else {
        printf("Appointment not found\n");
    }

    // Search for an appointment by email
    appointment = search_appointment_by_email(&list, "johndoe@example.com");
    if (appointment != NULL) {
        printf("Found appointment: %s\n", appointment->name);
    } else {
        printf("Appointment not found\n");
    }

    // Search for an appointment by phone number
    appointment = search_appointment_by_phone(&list, "555-1234");
    if (appointment != NULL) {
        printf("Found appointment: %s\n", appointment->name);
    } else {
        printf("Appointment not found\n");
    }

    // Search for an appointment by appointment time
    appointment = search_appointment_by_time(&list, 1100);
    if (appointment != NULL) {
        printf("Found appointment: %s\n", appointment->name);
    } else {
        printf("Appointment not found\n");
    }

    // Print the appointment list
    print_appointment_list(&list);

    return 0;
}