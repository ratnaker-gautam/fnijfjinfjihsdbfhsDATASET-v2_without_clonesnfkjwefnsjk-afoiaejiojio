//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    printf("Welcome to the C Phone Book!\n");
    printf("Please select an option:**\n");
    printf("1. Search for a name\n");
    printf("2. Add a name\n");
    printf("3. Delete a name\n");
    printf("4. Exit\n");

    int choice;
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            search_name();
            break;
        case 2:
            add_name();
            break;
        case 3:
            delete_name();
            break;
        case 4:
            exit(0);
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}

void search_name()
{
    printf("Enter the name you want to search for:");
    char name[20];
    scanf("%s", name);

    FILE *fp = fopen("phone_book.txt", "r");
    char line[100];

    while (fgets(line, 100, fp) != NULL)
    {
        char *name_in_file = strstr(line, name);
        if (name_in_file)
        {
            printf("Phone number for %s: %s\n", name, line);
        }
    }

    fclose(fp);
}

void add_name()
{
    printf("Enter the name you want to add:");
    char name[20];
    scanf("%s", name);

    printf("Enter the phone number for %s:", name);
    char number[20];
    scanf("%s", number);

    FILE *fp = fopen("phone_book.txt", "a");
    fprintf(fp, "%s: %s\n", name, number);

    fclose(fp);
}

void delete_name()
{
    printf("Enter the name you want to delete:");
    char name[20];
    scanf("%s", name);

    FILE *fp = fopen("phone_book.txt", "r");
    char line[100];

    FILE *fp_temp = fopen("temp.txt", "w");

    while (fgets(line, 100, fp) != NULL)
    {
        char *name_in_file = strstr(line, name);
        if (name_in_file)
        {
            continue;
        }
        fprintf(fp_temp, line);
    }

    fclose(fp);
    fclose(fp_temp);

    remove("phone_book.txt");
    rename("temp.txt", "phone_book.txt");
}