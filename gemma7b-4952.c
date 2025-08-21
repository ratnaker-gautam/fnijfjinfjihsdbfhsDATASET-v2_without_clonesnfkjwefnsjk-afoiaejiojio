//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
  system("CLS");
  system("COLOR 14");
  printf("#################################################################################\n");
  printf("#                                  EXAM SYSTEM V1.0                                #\n");
  printf("#################################################################################\n");
  printf("\n");
  printf("Please Select an Option:\n");
  printf("1. Register\n");
  printf("2. Login\n");
  printf("3. Exit\n");
  printf("\n");
  int choice = 0;
  scanf("%d", &choice);

  switch (choice)
  {
    case 1:
      system("CLS");
      system("COLOR 12");
      printf("#################################################################################\n");
      printf("#                                  REGISTRATION FORM                                #\n");
      printf("#################################################################################\n");
      printf("\n");
      printf("Enter your First Name:");
      char fn[20];
      scanf("%s", fn);

      printf("Enter your Last Name:");
      char ln[20];
      scanf("%s", ln);

      printf("Enter your Email Address:");
      char email[50];
      scanf("%s", email);

      printf("Enter your Password:");
      char password[20];
      scanf("%s", password);

      FILE *fp = fopen("data.txt", "a");
      fprintf(fp, "%s, %s, %s, %s\n", fn, ln, email, password);
      fclose(fp);

      system("CLS");
      system("COLOR 13");
      printf("#################################################################################\n");
      printf("#                                  THANK YOU FOR REGISTERING!                                #\n");
      printf("#################################################################################\n");
      break;

    case 2:
      system("CLS");
      system("COLOR 12");
      printf("#################################################################################\n");
      printf("#                                  LOGIN FORM                                #\n");
      printf("#################################################################################\n");
      printf("\n");
      printf("Enter your Email Address:");
      char email1[50];
      scanf("%s", email1);

      printf("Enter your Password:");
      char password1[20];
      scanf("%s", password1);

      FILE *fp1 = fopen("data.txt", "r");
      char *fn1 = NULL;
      char *ln1 = NULL;
      char *email2 = NULL;
      char *password2 = NULL;
      while (fscanf(fp1, "%s, %s, %s, %s\n", fn1, ln1, email2, password2) != EOF)
      {
        if (strcmp(email2, email1) == 0 && strcmp(password2, password1) == 0)
        {
          system("CLS");
          system("COLOR 13");
          printf("#################################################################################\n");
          printf("#                                  WELCOME BACK, %s %s!                                #\n", fn1, ln1);
          printf("#################################################################################\n");
          break;
        }
      }
      fclose(fp1);

      system("CLS");
      system("COLOR 11");
      printf("#################################################################################\n");
      printf("#                                  LOGIN FAILED!                                #\n");
      printf("#################################################################################\n");
      break;

    case 3:
      system("CLS");
      system("COLOR 13");
      printf("#################################################################################\n");
      printf("#                                  THANK YOU FOR USING THE EXAM SYSTEM!                                #\n");
      printf("#################################################################################\n");
      break;
  }

  return 0;
}