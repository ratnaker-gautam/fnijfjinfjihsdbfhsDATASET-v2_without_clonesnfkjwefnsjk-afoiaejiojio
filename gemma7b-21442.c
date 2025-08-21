//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>

int main()
{
  char buffer[1024] = {0};
  char *p = NULL;
  int i = 0, j = 0, k = 0, l = 0, f = 0, t = 0;

  FILE *fp = fopen("/dev/log", "r");
  if (fp == NULL)
  {
    return EXIT_FAILURE;
  }

  while (fgets(buffer, 1024, fp) != NULL)
  {
    p = strstr(buffer, "WARNING");
    if (p != NULL)
    {
      k = 1;
      printf("WARNING detected!\n");
    }

    p = strstr(buffer, "ERROR");
    if (p != NULL)
    {
      l = 1;
      printf("ERROR detected!\n");
    }

    p = strstr(buffer, "CRITICAL");
    if (p != NULL)
    {
      f = 1;
      printf("CRITICAL error detected!\n");
    }

    p = strstr(buffer, "TROUBLEShoot");
    if (p != NULL)
    {
      t = 1;
      printf("TROUBLEShoot needed!\n");
    }

    if (k || l || f || t)
    {
      system("/bin/mail -s 'System Alert' my@email.com < /dev/log");
    }

    memset(buffer, 0, 1024);
  }

  fclose(fp);

  return EXIT_SUCCESS;
}