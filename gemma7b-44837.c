//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

void main()
{
  int num_records = 0;
  int record_size = 10;
  int i = 0;
  int choice = 0;
  int data[record_size];

  printf("Welcome to the C Database Simulator!\n");

  while (choice != 5)
  {
    printf("Please select an option:\n");
    printf("1. Insert record\n");
    printf("2. Retrieve record\n");
    printf("3. Update record\n");
    printf("4. Delete record\n");
    printf("5. Exit\n");

    scanf("%d", &choice);

    switch (choice)
    {
      case 1:
        printf("Enter data for the record: ");
        scanf("%d", &data[num_records]);
        num_records++;
        break;

      case 2:
        printf("Enter the record number you want to retrieve: ");
        scanf("%d", &i);
        printf("Record data: %d\n", data[i]);
        break;

      case 3:
        printf("Enter the record number you want to update: ");
        scanf("%d", &i);
        printf("Enter new data for the record: ");
        scanf("%d", &data[i]);
        break;

      case 4:
        printf("Enter the record number you want to delete: ");
        scanf("%d", &i);
        for (int j = i; j < num_records; j++)
        {
          data[j] = data[j + 1];
        }
        num_records--;
        break;

      case 5:
        printf("Thank you for using the C Database Simulator.\n");
        break;

      default:
        printf("Invalid choice. Please try again.\n");
    }
  }

  return 0;
}