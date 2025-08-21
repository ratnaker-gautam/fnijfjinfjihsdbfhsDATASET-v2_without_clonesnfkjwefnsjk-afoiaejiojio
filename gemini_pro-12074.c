//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: Linus Torvalds
/*
 * Appointment Scheduler
 *
 * This program allows the user to schedule appointments.
 *
 * The program uses a linked list to store the appointments.
 * Each appointment has a time, a duration, and a description.
 *
 * The user can add, remove, and modify appointments.
 * The user can also view a list of all appointments.
 *
 * Written by Linus Torvalds
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DESC_LEN 100

struct appointment {
	time_t time;
	int duration;
	char description[MAX_DESC_LEN + 1];
	struct appointment *next;
};

struct appointment *head = NULL;

void add_appointment(time_t time, int duration, char *description)
{
	struct appointment *new_appointment;

	new_appointment = malloc(sizeof(struct appointment));
	if (new_appointment == NULL) {
		fprintf(stderr, "Error: malloc failed\n");
		exit(1);
	}

	new_appointment->time = time;
	new_appointment->duration = duration;
	strcpy(new_appointment->description, description);
	new_appointment->next = head;
	head = new_appointment;
}

void remove_appointment(time_t time)
{
	struct appointment *current_appointment = head;
	struct appointment *previous_appointment = NULL;

	while (current_appointment != NULL) {
		if (current_appointment->time == time) {
			if (previous_appointment == NULL) {
				head = current_appointment->next;
			} else {
				previous_appointment->next = current_appointment->next;
			}
			free(current_appointment);
			break;
		}
		previous_appointment = current_appointment;
		current_appointment = current_appointment->next;
	}
}

void modify_appointment(time_t time, int duration, char *description)
{
	struct appointment *current_appointment = head;

	while (current_appointment != NULL) {
		if (current_appointment->time == time) {
			current_appointment->duration = duration;
			strcpy(current_appointment->description, description);
			break;
		}
		current_appointment = current_appointment->next;
	}
}

void print_appointments()
{
	struct appointment *current_appointment = head;

	while (current_appointment != NULL) {
		printf("%s: %d minutes - %s\n", ctime(&current_appointment->time), current_appointment->duration, current_appointment->description);
		current_appointment = current_appointment->next;
	}
}

int main()
{
	int choice;

	while (1) {
		printf("1. Add appointment\n");
		printf("2. Remove appointment\n");
		printf("3. Modify appointment\n");
		printf("4. Print appointments\n");
		printf("5. Quit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);

		switch (choice) {
		case 1:
			{
				time_t time;
				int duration;
				char description[MAX_DESC_LEN + 1];

				printf("Enter the time of the appointment (in seconds since the epoch): ");
				scanf("%ld", &time);
				printf("Enter the duration of the appointment (in minutes): ");
				scanf("%d", &duration);
				printf("Enter the description of the appointment: ");
				scanf(" %[^\n]", description);

				add_appointment(time, duration, description);
				break;
			}
		case 2:
			{
				time_t time;

				printf("Enter the time of the appointment to remove (in seconds since the epoch): ");
				scanf("%ld", &time);

				remove_appointment(time);
				break;
			}
		case 3:
			{
				time_t time;
				int duration;
				char description[MAX_DESC_LEN + 1];

				printf("Enter the time of the appointment to modify (in seconds since the epoch): ");
				scanf("%ld", &time);
				printf("Enter the new duration of the appointment (in minutes): ");
				scanf("%d", &duration);
				printf("Enter the new description of the appointment: ");
				scanf(" %[^\n]", description);

				modify_appointment(time, duration, description);
				break;
			}
		case 4:
			print_appointments();
			break;
		case 5:
			exit(0);
		default:
			printf("Invalid choice\n");
		}
	}

	return 0;
}