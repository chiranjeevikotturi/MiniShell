#include "main.h"

char *getword(char *input)
{
  // Extract the first word (command) from input
  char *word = strtok(input, " ");
    return word;
}
char *internal_cmd[]={"cd","pwd","jobs","fg","bg",NULL};

int check_command_type(char *input)
{
  //logic to check the given commnad is external / internal / echo

  //TODO: Extract only the command from the given input
  //define getword function
  
  char temp[100];
  strncpy(temp,input,sizeof(temp)-1);
  temp[sizeof(temp)-1]='\0';

   char *cmd=getword(temp);
  // Check if the command is an internal command

   for(int i=0;internal_cmd[i]!=NULL;i++)
   {
     if(strcmp(cmd,internal_cmd[i])==0)
     return INTERNAL;
     else if(strcmp(cmd,"echo")==0)
     return ECHO;
   }
   
  // If not found in internal commands, return EXTERNAL
   return EXTERNAL;
}

// this is like insert first  so we arre storing and removing in a stack manner  LIFO

void add_stopped_process(pid_t pid, char *command) {
    ProcessNode *new_node = (ProcessNode *)malloc(sizeof(ProcessNode));
    new_node->pid = pid;
    strcpy(new_node->command, command);
    new_node->next = stopped_processes;
    stopped_processes = new_node;
}

// Function to remove a stopped process from the list     ---> this is like delete first 
void remove_stopped_process(pid_t pid) {
    ProcessNode *prev = NULL, *temp = stopped_processes;
    while (temp) {
        if (temp->pid == pid) {
            if (prev)
                prev->next = temp->next;
            else
                stopped_processes = temp->next;
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}


      