//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAMES 100
#define MAX_LEN 100

struct survivor {
	char name[MAX_LEN];
	char email[MAX_LEN];
	int status; // 0: alive, 1: missing, 2: dead
};

struct mailing_list {
	struct survivor survivors[MAX_NAMES];
	int num_survivors;
};

void add_survivor(struct mailing_list *list, char *name, char *email) {
	if (list->num_survivors >= MAX_NAMES) {
		printf("Error: Mailing list is full.\n");
		return;
	}
	strcpy(list->survivors[list->num_survivors].name, name);
	strcpy(list->survivors[list->num_survivors].email, email);
	list->survivors[list->num_survivors].status = 0;
	list->num_survivors++;
}

void remove_survivor(struct mailing_list *list, char *name) {
	for (int i = 0; i < list->num_survivors; i++) {
		if (strcmp(list->survivors[i].name, name) == 0) {
			list->survivors[i].status = 1; // mark as missing
			return;
		}
	}
	printf("Error: Survivor not found.\n");
}

void mark_survivor_dead(struct mailing_list *list, char *name) {
	for (int i = 0; i < list->num_survivors; i++) {
		if (strcmp(list->survivors[i].name, name) == 0) {
			list->survivors[i].status = 2; // mark as dead
			return;
		}
	}
	printf("Error: Survivor not found.\n");
}

void send_message(struct mailing_list *list, char *subject, char *body) {
	printf("Sending message to %d survivors:\n", list->num_survivors);
	for (int i = 0; i < list->num_survivors; i++) {
		if (list->survivors[i].status == 0) {
			printf("To: %s <%s>\n", list->survivors[i].name, list->survivors[i].email);
		}
	}
	printf("Subject: %s\n", subject);
	printf("Body: %s\n", body);
}

int main() {
	struct mailing_list list;
	list.num_survivors = 0;
	
	// Add some survivors to the list
	add_survivor(&list, "John Doe", "john.doe@survivor.com");
	add_survivor(&list, "Jane Doe", "jane.doe@survivor.com");
	add_survivor(&list, "Bob Smith", "bob.smith@survivor.com");
	add_survivor(&list, "Alice Johnson", "alice.johnson@survivor.com");
	
	// Remove a survivor from the list
	remove_survivor(&list, "Bob Smith");
	
	// Mark a survivor as dead
	mark_survivor_dead(&list, "Jane Doe");
	
	// Send a message to the survivors
	send_message(&list, "Supplies Update", "We have received a new shipment of supplies. Please gather at the base camp at 10:00 AM tomorrow to collect them.");
	
	return 0;
}