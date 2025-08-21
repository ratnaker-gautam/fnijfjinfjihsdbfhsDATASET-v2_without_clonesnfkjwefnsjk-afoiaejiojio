//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare a struct to represent a resume.
typedef struct {
  char *name;
  char *email;
  char *phone;
  char *skills;
  char *education;
  char *experience;
} Resume;

// Declare a function to parse a resume from a file.
Resume *parse_resume(char *filename) {
  // Open the file.
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return NULL;
  }

  // Create a new resume.
  Resume *resume = malloc(sizeof(Resume));
  if (resume == NULL) {
    return NULL;
  }

  // Read the name.
  char name[256];
  fscanf(file, "%s", name);
  resume->name = strdup(name);

  // Read the email.
  char email[256];
  fscanf(file, "%s", email);
  resume->email = strdup(email);

  // Read the phone.
  char phone[256];
  fscanf(file, "%s", phone);
  resume->phone = strdup(phone);

  // Read the skills.
  char skills[1024];
  fscanf(file, "%s", skills);
  resume->skills = strdup(skills);

  // Read the education.
  char education[1024];
  fscanf(file, "%s", education);
  resume->education = strdup(education);

  // Read the experience.
  char experience[1024];
  fscanf(file, "%s", experience);
  resume->experience = strdup(experience);

  // Close the file.
  fclose(file);

  // Return the resume.
  return resume;
}

// Declare a function to print a resume.
void print_resume(Resume *resume) {
  // Print the name.
  printf("Name: %s\n", resume->name);

  // Print the email.
  printf("Email: %s\n", resume->email);

  // Print the phone.
  printf("Phone: %s\n", resume->phone);

  // Print the skills.
  printf("Skills: %s\n", resume->skills);

  // Print the education.
  printf("Education: %s\n", resume->education);

  // Print the experience.
  printf("Experience: %s\n", resume->experience);
}

// Declare a function to free the memory allocated for a resume.
void free_resume(Resume *resume) {
  // Free the name.
  free(resume->name);

  // Free the email.
  free(resume->email);

  // Free the phone.
  free(resume->phone);

  // Free the skills.
  free(resume->skills);

  // Free the education.
  free(resume->education);

  // Free the experience.
  free(resume->experience);

  // Free the resume itself.
  free(resume);
}

// Declare a function to create a linked list of resumes.
typedef struct node {
  Resume *resume;
  struct node *next;
} Node;

Node *create_linked_list_of_resumes(char **filenames, int num_filenames) {
  // Create a new linked list.
  Node *head = NULL;

  // Iterate over the filenames.
  for (int i = 0; i < num_filenames; i++) {
    // Parse the resume.
    Resume *resume = parse_resume(filenames[i]);
    if (resume == NULL) {
      continue;
    }

    // Create a new node.
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
      free_resume(resume);
      continue;
    }

    // Set the node's resume.
    node->resume = resume;

    // Set the node's next pointer.
    node->next = head;

    // Set the head of the linked list.
    head = node;
  }

  // Return the head of the linked list.
  return head;
}

// Declare a function to print a linked list of resumes.
void print_linked_list_of_resumes(Node *head) {
  // Iterate over the linked list.
  while (head != NULL) {
    // Print the resume.
    print_resume(head->resume);

    // Move to the next node.
    head = head->next;
  }
}

// Declare a function to free the memory allocated for a linked list of resumes.
void free_linked_list_of_resumes(Node *head) {
  // Iterate over the linked list.
  while (head != NULL) {
    // Free the resume.
    free_resume(head->resume);

    // Free the node.
    Node *next = head->next;
    free(head);

    // Move to the next node.
    head = next;
  }
}

// Declare a function to test the resume parsing system.
void test_resume_parsing_system() {
  // Create an array of filenames.
  char *filenames[] = {
    "resume1.txt",
    "resume2.txt",
    "resume3.txt",
  };

  // Create a linked list of resumes.
  Node *head = create_linked_list_of_resumes(filenames, 3);

  // Print the linked list of resumes.
  print_linked_list_of_resumes(head);

  // Free the linked list of resumes.
  free_linked_list_of_resumes(head);
}

// Declare the main function.
int main() {
  // Test the resume parsing system.
  test_resume_parsing_system();

  return 0;
}