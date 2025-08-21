//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
   if (argc!= 3)
   {
      fprintf(stderr,"Usage: %s source_file destination_dir\n", argv[0]);
      exit(EXIT_FAILURE);
   }

   int source_fd[2],dest_fd[2];
   pid_t childpid;
   char command[100];

   if (pipe(source_fd) || pipe(dest_fd))
   {
      perror("Pipe error");
      exit(EXIT_FAILURE);
   }

   childpid = fork();

   if (childpid < 0)
   {
      perror("Fork error");
      exit(EXIT_FAILURE);
   }

   if (childpid > 0)
   { // parent process
      close(source_fd[0]);
      close(dest_fd[1]);

      sprintf(command,"cp %s %s", argv[1], argv[2]);
      execlp("cp","cp",command,NULL);
   }
   else
   { // child process
      close(source_fd[1]);
      dup2(dest_fd[0],STDOUT_FILENO);
      close(dest_fd[0]);

      execlp("cp","cp",argv[1],NULL);
   }

   return 0;
}