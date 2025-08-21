//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PATIENTS 100
#define MAX_APPOINTMENTS 100

typedef struct {
    int id;
    char name[100];
    int age;
    int gender;
    int appointment_id;
} Patient;

typedef struct {
    int id;
    char name[100];
    int date;
    int start_time;
    int end_time;
} Appointment;

Patient patients[MAX_PATIENTS];
int num_patients = 0;

Appointment appointments[MAX_APPOINTMENTS];
int num_appointments = 0;

void add_patient(Patient patient) {
    if (num_patients < MAX_PATIENTS) {
        patients[num_patients].id = num_patients;
        strcpy(patients[num_patients].name, patient.name);
        patients[num_patients].age = patient.age;
        patients[num_patients].gender = patient.gender;
        num_patients++;
    }
}

void add_appointment(Appointment appointment) {
    if (num_appointments < MAX_APPOINTMENTS) {
        appointments[num_appointments].id = num_appointments;
        strcpy(appointments[num_appointments].name, appointment.name);
        appointments[num_appointments].date = appointment.date;
        appointments[num_appointments].start_time = appointment.start_time;
        appointments[num_appointments].end_time = appointment.end_time;
        num_appointments++;
    }
}

void display_patients() {
    for (int i = 0; i < num_patients; i++) {
        printf("Patient %d: %s, %d years old, %s\n", i + 1, patients[i].name, patients[i].age, (patients[i].gender == 0)? "Male" : "Female");
    }
}

void display_appointments() {
    for (int i = 0; i < num_appointments; i++) {
        printf("Appointment %d: %s, on %d at %d-%d\n", i + 1, appointments[i].name, appointments[i].date, appointments[i].start_time, appointments[i].end_time);
    }
}

int main() {
    srand(time(NULL));

    int choice;
    do {
        printf("Welcome to the C Appointment Scheduler!\n");
        printf("1. Add Patient\n");
        printf("2. Add Appointment\n");
        printf("3. Display Patients\n");
        printf("4. Display Appointments\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                Patient patient;
                printf("Enter patient name: ");
                scanf("%s", patient.name);
                printf("Enter patient age: ");
                scanf("%d", &patient.age);
                printf("Enter patient gender (0 for male, 1 for female): ");
                scanf("%d", &patient.gender);
                add_patient(patient);
                break;
            case 2:
                Appointment appointment;
                printf("Enter appointment name: ");
                scanf("%s", appointment.name);
                printf("Enter appointment date (MM/DD/YYYY): ");
                scanf("%s", appointment.date);
                printf("Enter appointment start time (HH:MM): ");
                scanf("%s", appointment.start_time);
                printf("Enter appointment end time (HH:MM): ");
                scanf("%s", appointment.end_time);
                add_appointment(appointment);
                break;
            case 3:
                display_patients();
                break;
            case 4:
                display_appointments();
                break;
            case 5:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice!= 5);

    return 0;
}