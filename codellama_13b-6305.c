//Code Llama-13B DATASET v1.0 Category: Appointment Scheduler ; Style: dynamic
// Dynamic Appointment Scheduler Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define appointment struct
typedef struct {
    int id;
    char name[50];
    char date[11];
    char time[11];
    char location[50];
    char notes[200];
} Appointment;

// Function to add an appointment
void addAppointment(Appointment *appointment) {
    FILE *fp = fopen("appointments.txt", "a");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }
    fprintf(fp, "%d,%s,%s,%s,%s,%s\n", appointment->id, appointment->name, appointment->date, appointment->time, appointment->location, appointment->notes);
    fclose(fp);
}

// Function to delete an appointment
void deleteAppointment(int id) {
    FILE *fp = fopen("appointments.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }
    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL) {
        printf("Error opening file\n");
        fclose(fp);
        return;
    }
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        if (atoi(line) == id) {
            continue;
        }
        fputs(line, temp);
    }
    fclose(fp);
    fclose(temp);
    remove("appointments.txt");
    rename("temp.txt", "appointments.txt");
}

// Function to print appointments
void printAppointments() {
    FILE *fp = fopen("appointments.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        Appointment appointment;
        sscanf(line, "%d,%[^,],%[^,],%[^,],%[^,],%[^\n]", &appointment.id, appointment.name, appointment.date, appointment.time, appointment.location, appointment.notes);
        printf("%d. %s - %s (%s) %s\n", appointment.id, appointment.date, appointment.time, appointment.location, appointment.notes);
    }
    fclose(fp);
}

int main() {
    Appointment appointment;
    appointment.id = 1;
    strcpy(appointment.name, "John Doe");
    strcpy(appointment.date, "2023-02-21");
    strcpy(appointment.time, "10:00 AM");
    strcpy(appointment.location, "Office");
    strcpy(appointment.notes, "Meeting with client");
    addAppointment(&appointment);

    appointment.id = 2;
    strcpy(appointment.name, "Jane Doe");
    strcpy(appointment.date, "2023-02-21");
    strcpy(appointment.time, "2:00 PM");
    strcpy(appointment.location, "Home");
    strcpy(appointment.notes, "Dinner with family");
    addAppointment(&appointment);

    appointment.id = 3;
    strcpy(appointment.name, "Bob Smith");
    strcpy(appointment.date, "2023-02-22");
    strcpy(appointment.time, "10:00 AM");
    strcpy(appointment.location, "Office");
    strcpy(appointment.notes, "Meeting with client");
    addAppointment(&appointment);

    deleteAppointment(1);

    printAppointments();

    return 0;
}