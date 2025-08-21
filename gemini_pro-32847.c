//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 100

typedef struct {
  char name[MAX_LINE_LENGTH];
  char email[MAX_LINE_LENGTH];
} contact;

contact contacts[MAX_LINES];
int num_contacts = 0;

void load_contacts(char *filename) {
  FILE *fp;
  char line[MAX_LINE_LENGTH];

  fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
    char *name, *email;

    name = strtok(line, ",");
    email = strtok(NULL, "\n");

    if (name != NULL && email != NULL) {
      strcpy(contacts[num_contacts].name, name);
      strcpy(contacts[num_contacts].email, email);
      num_contacts++;
    }
  }

  fclose(fp);
}

void save_contacts(char *filename) {
  FILE *fp;
  int i;

  fp = fopen(filename, "w");
  if (fp == NULL) {
    perror("Error opening file");
    exit(1);
  }

  for (i = 0; i < num_contacts; i++) {
    fprintf(fp, "%s,%s\n", contacts[i].name, contacts[i].email);
  }

  fclose(fp);
}

void add_contact(char *name, char *email) {
  if (num_contacts == MAX_LINES) {
    printf("Error: Contact list is full\n");
    return;
  }

  strcpy(contacts[num_contacts].name, name);
  strcpy(contacts[num_contacts].email, email);
  num_contacts++;
}

void delete_contact(char *name) {
  int i;

  for (i = 0; i < num_contacts; i++) {
    if (strcmp(contacts[i].name, name) == 0) {
      for (; i < num_contacts - 1; i++) {
        contacts[i] = contacts[i + 1];
      }
      num_contacts--;
      return;
    }
  }

  printf("Error: Contact not found\n");
}

void print_contacts() {
  int i;

  for (i = 0; i < num_contacts; i++) {
    printf("%s, %s\n", contacts[i].name, contacts[i].email);
  }
}

int main(int argc, char **argv) {
  char filename[] = "contacts.txt";
  int option;

  while ((option = getopt(argc, argv, "a:d:l")) != -1) {
    switch (option) {
      case 'a':
        add_contact(optarg, argv[optind]);
        save_contacts(filename);
        break;
      case 'd':
        delete_contact(optarg);
        save_contacts(filename);
        break;
      case 'l':
        load_contacts(filename);
        print_contacts();
        break;
      default:
        printf("Usage: %s [-a name email] [-d name] [-l]\n", argv[0]);
        exit(1);
    }
  }

  return 0;
}