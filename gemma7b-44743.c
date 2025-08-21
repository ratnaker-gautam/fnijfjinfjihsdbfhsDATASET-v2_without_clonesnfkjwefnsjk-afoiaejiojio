//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Welcome to the Neon City Exam Hall!\n");
    printf("-------------------------\n");
    printf("Please select an option:\n");
    printf("1. Register\n");
    printf("2. Login\n");
    printf("3. View Results\n");
    printf("4. Exit\n");

    int choice = 0;
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            system("clear");
            printf("Enter your name:");
            char name[20];
            scanf("%s", name);

            printf("Enter your email:");
            char email[50];
            scanf("%s", email);

            printf("Enter your password:");
            char password[20];
            scanf("%s", password);

            FILE *fp = fopen("data.txt", "a");
            fprintf(fp, "%s, %s, %s\n", name, email, password);
            fclose(fp);

            system("clear");
            printf("Your registration is complete. Please login to continue.\n");
            break;

        case 2:
            system("clear");
            printf("Enter your email:");
            char email2[50];
            scanf("%s", email2);

            printf("Enter your password:");
            char password2[20];
            scanf("%s", password2);

            FILE *fp2 = fopen("data.txt", "r");
            char line[100];
            int found = 0;

            while (fgets(line, 100, fp2) != NULL)
            {
                char *name2 = strchr(line, ",");
                char *email3 = strchr(line, ",");
                char *password3 = strchr(line, "\n");

                if (strcmp(email2, email3) == 0 && strcmp(password2, password3) == 0)
                {
                    found = 1;
                    system("clear");
                    printf("Welcome, %s. Please select an exam:\n", name2);
                    break;
                }
            }

            if (found == 0)
            {
                system("clear");
                printf("Invalid credentials. Please try again.\n");
            }
            fclose(fp2);
            break;

        case 3:
            system("clear");
            printf("Enter your email:");
            char email3[50];
            scanf("%s", email3);

            FILE *fp3 = fopen("data.txt", "r");
            char line2[100];
            int found2 = 0;

            while (fgets(line2, 100, fp3) != NULL)
            {
                char *name3 = strchr(line2, ",");
                char *email4 = strchr(line2, ",");
                char *password4 = strchr(line2, "\n");

                if (strcmp(email3, email4) == 0)
                {
                    found2 = 1;
                    system("clear");
                    printf("Your results:\n");
                    break;
                }
            }

            if (found2 == 0)
            {
                system("clear");
                printf("Invalid email. Please try again.\n");
            }
            fclose(fp3);
            break;

        case 4:
            system("clear");
            printf("Thank you for using the Neon City Exam Hall. See you next time!\n");
            break;
    }

    return 0;
}