//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct appointment {
    char *name;
    int day;
    int month;
    int year;
    int hour;
    int minute;
    int duration;
    struct appointment *next;
} appointment;

appointment *create_appointment(char *name, int day, int month, int year, int hour, int minute, int duration) {
    appointment *new_appointment = malloc(sizeof(appointment));
    new_appointment->name = malloc(strlen(name) + 1);
    strcpy(new_appointment->name, name);
    new_appointment->day = day;
    new_appointment->month = month;
    new_appointment->year = year;
    new_appointment->hour = hour;
    new_appointment->minute = minute;
    new_appointment->duration = duration;
    new_appointment->next = NULL;
    return new_appointment;
}

void print_appointment(appointment *appointment) {
    printf("%s: %d/%d/%d %d:%d for %d minutes\n", appointment->name, appointment->day, appointment->month, appointment->year, appointment->hour, appointment->minute, appointment->duration);
}

void free_appointment(appointment *appointment) {
    free(appointment->name);
    free(appointment);
}

void add_appointment(appointment **head, appointment *new_appointment) {
    if (*head == NULL) {
        *head = new_appointment;
    } else {
        add_appointment(&(*head)->next, new_appointment);
    }
}

void remove_appointment(appointment **head, appointment *appointment_to_remove) {
    if (*head == NULL) {
        return;
    } else if (*head == appointment_to_remove) {
        *head = (*head)->next;
        free_appointment(appointment_to_remove);
    } else {
        remove_appointment(&(*head)->next, appointment_to_remove);
    }
}

void find_appointment(appointment *head, char *name) {
    if (head == NULL) {
        return;
    } else if (strcmp(head->name, name) == 0) {
        print_appointment(head);
        return;
    } else {
        find_appointment(head->next, name);
    }
}

void print_appointments(appointment *head) {
    if (head == NULL) {
        return;
    } else {
        print_appointment(head);
        print_appointments(head->next);
    }
}

int main() {
    appointment *head = NULL;
    add_appointment(&head, create_appointment("John Doe", 1, 1, 2023, 10, 0, 30));
    add_appointment(&head, create_appointment("Jane Doe", 2, 1, 2023, 11, 0, 60));
    add_appointment(&head, create_appointment("Jack Doe", 3, 1, 2023, 12, 0, 90));
    print_appointments(head);
    find_appointment(head, "John Doe");
    remove_appointment(&head, create_appointment("Jane Doe", 2, 1, 2023, 11, 0, 60));
    print_appointments(head);
    return 0;
}