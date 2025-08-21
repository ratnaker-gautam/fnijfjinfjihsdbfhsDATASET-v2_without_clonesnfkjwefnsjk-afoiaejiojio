//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 100

struct subscriber {
	char name[MAX_LINE_LENGTH];
	char email[MAX_LINE_LENGTH];
};

struct mailing_list {
	struct subscriber subscribers[MAX_LINES];
	int num_subscribers;
};

void add_subscriber(struct mailing_list *list, char *name, char *email) {
	if (list->num_subscribers == MAX_LINES) {
		fprintf(stderr, "Error: Mailing list is full.\n");
		return;
	}

	strcpy(list->subscribers[list->num_subscribers].name, name);
	strcpy(list->subscribers[list->num_subscribers].email, email);
	list->num_subscribers++;
}

void remove_subscriber(struct mailing_list *list, char *name) {
	int i;

	for (i = 0; i < list->num_subscribers; i++) {
		if (strcmp(list->subscribers[i].name, name) == 0) {
			list->subscribers[i] = list->subscribers[list->num_subscribers - 1];
			list->num_subscribers--;
			return;
		}
	}

	fprintf(stderr, "Error: Subscriber not found.\n");
}

void send_email(struct mailing_list *list, char *subject, char *body) {
	int i;

	for (i = 0; i < list->num_subscribers; i++) {
		printf("To: %s <%s>\n", list->subscribers[i].name, list->subscribers[i].email);
		printf("Subject: %s\n", subject);
		printf("Body: %s\n\n", body);
	}
}

int main(int argc, char *argv[]) {
	struct mailing_list list;
	char line[MAX_LINE_LENGTH];

	list.num_subscribers = 0;

	while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
		char *name = strtok(line, " ");
		char *email = strtok(NULL, "\n");

		if (name == NULL || email == NULL) {
			continue;
		}

		add_subscriber(&list, name, email);
	}

	send_email(&list, "Test Email", "This is a test email.");

	return 0;
}