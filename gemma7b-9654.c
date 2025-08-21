//Gemma-7B DATASET v1.0 Category: Digital Diary ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

void journey_through_the_digital_dairy(void)
{
  int choice = 0;
  char name[20] = "";
  char entry[1000] = "";

  printf("Welcome to the Enchanted Digital Dairy!\n");
  printf("Please create a name for your digital diary: ");
  scanf("%s", name);

  printf("Hello, %s! Let's embark on a journey through your digital dairy!\n", name);

  while (choice != 3)
  {
    printf("What would you like to do?\n");
    printf("1. Read entries\n");
    printf("2. Write an entry\n");
    printf("3. Exit\n");

    scanf("%d", &choice);

    switch (choice)
    {
      case 1:
        read_entries(name, entry);
        break;
      case 2:
        write_entry(name, entry);
        break;
      case 3:
        printf("Thank you for visiting the Enchanted Digital Dairy, %s. See you next time.\n", name);
        break;
      default:
        printf("Invalid choice. Please try again.\n");
    }
  }
}

void read_entries(char *name, char *entry)
{
  FILE *fp;
  fp = fopen(name, "r");

  if (fp == NULL)
  {
    printf("Error opening file.\n");
    return;
  }

  printf("Here are your entries:\n");

  while (fscanf(fp, "%[^\n]%*c", entry) != EOF)
  {
    printf("%s\n", entry);
  }

  fclose(fp);
}

void write_entry(char *name, char *entry)
{
  FILE *fp;
  fp = fopen(name, "a");

  if (fp == NULL)
  {
    printf("Error opening file.\n");
    return;
  }

  fprintf(fp, "%s\n", entry);

  fclose(fp);
}

int main()
{
  journey_through_the_digital_dairy();

  return 0;
}