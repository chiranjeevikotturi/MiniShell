#include "main.h"
void list_jobs() {
    ProcessNode *temp = stopped_processes;
    if (!temp) {
        printf("No stopped jobs\n");
        return;
    }
    while (temp) {
        printf("[%d] Stopped - %s\n", temp->pid, temp->command);
        temp = temp->next;
    }
}

void bg() {
    if (!stopped_processes) {
        printf("No stopped jobs to resume\n");
        return;
    }

    pid_t pid = stopped_processes->pid;
    printf("Resuming process %d in background\n", pid);
    
    remove_stopped_process(pid);
    kill(pid, SIGCONT);  // Send SIGCONT to resume execution
}

void fg() {
    if (!stopped_processes) {
        printf("No stopped jobs to resume\n");
        return;
    }

    pid_t pid = stopped_processes->pid;
    remove_stopped_process(pid);  // Remove from stopped jobs

    printf("Resuming process %d in foreground\n", pid);
    
    
    if(kill(pid, SIGCONT)== -1){    // Send SIGCONT to continue execution
    perror("Failed to resume process\n");
    return;
    }
     
    foreground_pid = pid;
    int stat;
    if(waitpid(pid, &stat, WUNTRACED)==-1){  // Wait until process finishes
    perror("waitpid failed");
    }
 
    foreground_pid = -1;
}


void execute_internal_command(char *input)
{
 
  //1.cd 2.PWD 3.jobs 4.fg 5.bg
  
  //cd --> int chdir(const char *path);   
  //pwd -->char *get_current_dir_name(void);-->returns absolute path of PWD
  //jobs=> display the pending porcess with status
  //fg==> resumes the recently stopped process in foreground
  //gb=>  resumes the recently stopped process in the background

  if(strncmp(input,"cd ",3)==0)
  {
   char *path = input + 3;
   if(chdir(path)==0) 
   printf("change the directory to %s\n",path);
   else
   perror(" cd failed");
   }
   else if (strcmp(input,"pwd")==0)
   {
    char *cwd = get_current_dir_name();
    printf("Current Directory: %s\n",cwd);
   }
   else if(strcmp(input,"jobs")==0)
   {
     list_jobs();
   }
   else if(strcmp(input,"fg")==0)
   {
    fg();
   }
   else if(strcmp(input,"bg")==0)
   {
    bg();
   }
   else{
    printf("Invalid Internal commnad %s\n",input);
    }
}