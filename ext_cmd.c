#include "main.h"

int exit_val;
int execute_external_commands(char *input)
{
   char *cmds[100];
   char input_copy[100];
   strncpy(input_copy, input, sizeof(input_copy) - 1);
   input_copy[sizeof(input_copy) - 1] = '\0';
   
   char *token = strtok(input_copy, "|");
   int num_cmds = 0;
   while (token != NULL)
   {
       cmds[num_cmds++] = token;
       token = strtok(NULL, "|");
   }
   
   int pipes[num_cmds - 1][2];
   for (int i = 0; i < num_cmds - 1; i++)
   {
       if (pipe(pipes[i]) == -1)
       {
           perror("pipe");
           return FAILURE;
       }
   }
   
   for (int i = 0; i < num_cmds; i++)
   {
       pid_t ret = fork();
       if (ret == 0)
       {
           char *cmd[100];
           char cmd_copy[100];
           strncpy(cmd_copy, cmds[i], sizeof(cmd_copy) - 1);
           cmd_copy[sizeof(cmd_copy) - 1] = '\0';
           
           char *arg = strtok(cmd_copy, " ");
           int j = 0;
           while (arg != NULL)
           {
               cmd[j++] = arg;
               arg = strtok(NULL, " ");
           }
           cmd[j] = NULL;
           
           if (i > 0)
               dup2(pipes[i - 1][0], STDIN_FILENO);
           
           if (i < num_cmds - 1)
               dup2(pipes[i][1], STDOUT_FILENO);
           
           for (int k = 0; k < num_cmds - 1; k++)
           {
               close(pipes[k][0]);
               close(pipes[k][1]);
           }
           
           execvp(cmd[0], cmd);
           exit(errno);
       }
       else if (ret > 0)
       {
           foreground_pid = ret;
           strcpy(foreground_command, cmds[i]);
       }
       else
       {
           perror("fork");
           return FAILURE;
       }
   }
   
   for (int i = 0; i < num_cmds - 1; i++)
   {
       close(pipes[i][0]);
       close(pipes[i][1]);
   }
   
   for (int i = 0; i < num_cmds; i++)
   {
       int status;
       pid_t ret = waitpid(-1, &status, WUNTRACED);
       if (ret == -1)
       {
           perror("waitpid");
           return FAILURE;
       }
       
       if (WIFEXITED(status))
           printf("The child %d terminated normally with value %d\n", ret, (exit_val = WEXITSTATUS(status)));
       else if (WIFSIGNALED(status))
       {
           printf("The child %d terminated abnormally by receiving the signal %d\n", ret, (exit_val = WTERMSIG(status)));
           exit_val = 128 + WTERMSIG(status);
       }
       else if (WIFSTOPPED(status))
       {
           printf("The child %d stopped by receiving the signal %d\n", ret, (exit_val = WSTOPSIG(status)));
           exit_val = 128 + WSTOPSIG(status);
       }
   }
   
   foreground_pid = -1;
   return exit_val;
}