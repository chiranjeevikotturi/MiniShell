#include "main.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

 //customizable prompt
extern int exit_val;
void handle_signal(int signum)
{
  switch(signum)
  {
    case SIGINT:
		  
                  if(foreground_pid >0){
		  printf("process %d terminateded by SIGINT\n",foreground_pid);
                  kill(foreground_pid, SIGINT);
		  foreground_pid = -1;  // Reset after killing
                  }
		  break;
    case SIGTSTP:
		 
                  if(foreground_pid >0){
                  kill(foreground_pid, SIGTSTP);

                  printf("process %d stopped\n",foreground_pid);

		  add_stopped_process(foreground_pid,foreground_command);

		  foreground_pid=-1;
 		  }
		   break;
                  
   }
}
void echo(char *input)
{
  //input : echo $$
 /* TODO:
      after echo if we have 
      $$->PID of the minishell (getpid())
      $?->print the exit value of the previous program executed
      $SHELL-> print absolute path */
 
    if(strcmp(input+5,"$$")==0)
     printf("%d\n",getpid());

   else if(strcmp(input+5,"$?")==0)
     printf("%d\n",exit_val);
 
  else if(strcmp(input+5,"$SHELL")==0)
   {  
    char *cwd = get_current_dir_name();
    printf("Current Directory: %s\n",cwd);
    free(cwd);
   }
 
  //echo with any string-->print that string
  else
   printf("%s\n",input+5);
    
}
   
      ProcessNode *stopped_processes = NULL;  // Head of stopped processes list
      pid_t foreground_pid = -1;              // Foreground process ID
      char foreground_command[100];            // Command running in foreground     
int main()
{
  //default prompt should be displayed as minishell$ it should be modifiable using PS1 Variable

  char input[50],prompt[50]="minishell$";
  short int cmd_type;
  
  //ToDo Register the SIGINT and SIGTSTP signal;
  //in the signal handler check for the child process
  // if the signal is SIGINT : that child process (Foreground process) should be terminated by receiving the SIGINT
  // if the signal is SIGTSTP : that child process should be stopping the execution, (creating the linked list of pending/stopped process).
    
       

    signal(SIGINT, handle_signal);
    signal(SIGTSTP, handle_signal);
 while(1)
 {
   printf("%s",prompt);

   if(fgets(input,sizeof(input),stdin)==NULL)   //assume user i/p is PS1=NEW_PROMPT$;
    break;
    
    input[strcspn(input, "\n")] = '\0';  // Remove newline safely

    if(strlen(input)==0)
    continue;
    //else
   //input[strlen(input)-1]=0;//replace newline with null

    if(strcmp(input,"exit")==0)
    {
      return SUCCESS;
    }
    else if(!strncmp(input,"PS1=",4))
    {
    //change the default prompt into this NEW_PROMPT$)
     strcpy(prompt,input + 4);
    }
    
     cmd_type = check_command_type(input);
    if(cmd_type == EXTERNAL)
	execute_external_commands(input);
    else if(cmd_type == INTERNAL)
	execute_internal_command(input);
    else if(cmd_type == ECHO)
	echo(input);
  }
   return 0;
}