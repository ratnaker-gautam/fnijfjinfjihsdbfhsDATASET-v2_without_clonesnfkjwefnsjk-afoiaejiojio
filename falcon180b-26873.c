//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Appointment {
    char *name;
    char *date;
    char *time;
    struct Appointment *next;
};

struct Appointment *head = NULL;

void addAppointment(char *name, char *date, char *time) {
    struct Appointment *newAppointment = (struct Appointment *) malloc(sizeof(struct Appointment));
    newAppointment->name = name;
    newAppointment->date = date;
    newAppointment->time = time;
    newAppointment->next = NULL;
    if (head == NULL) {
        head = newAppointment;
    } else {
        struct Appointment *temp = head;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = newAppointment;
    }
}

void deleteAppointment(char *name) {
    struct Appointment *temp = head;
    while (temp!= NULL) {
        if (strcmp(temp->name, name) == 0) {
            struct Appointment *delAppointment = temp;
            temp = temp->next;
            free(delAppointment->name);
            free(delAppointment->date);
            free(delAppointment->time);
            free(delAppointment);
            return;
        }
        temp = temp->next;
    }
    printf("Appointment not found.\n");
}

void viewAppointments() {
    if (head == NULL) {
        printf("No appointments.\n");
        return;
    }
    struct Appointment *temp = head;
    while (temp!= NULL) {
        printf("Name: %s\nDate: %s\nTime: %s\n", temp->name, temp->date, temp->time);
        temp = temp->next;
    }
}

int main() {
    srand(time(0));
    int choice;
    while (1) {
        printf("1. Add appointment\n2. Delete appointment\n3. View appointments\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char name[20], date[20], time[20];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter date (dd/mm/yyyy): ");
                scanf("%s", date);
                printf("Enter time (hh:mm): ");
                scanf("%s", time);
                addAppointment(name, date, time);
                break;
            case 2:
                printf("Enter name of appointment to delete: ");
                char delName[20];
                scanf("%s", delName);
                deleteAppointment(delName);
                break;
            case 3:
                viewAppointments();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}