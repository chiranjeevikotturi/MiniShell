#ifndef MAIN_H
#define MAIN_H


#define SUCCESS 0
#define FAILURE -1

#define EXTERNAL 1
#define INTERNAL 2
#define ECHO 3
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

int execute_external_commands(char *input);

void execute_internal_command(char *input);

int check_command_type(char *input);

void echo(char *input);

char *getword(char *input);

void add_stopped_process(pid_t pid, char *command);

void remove_stopped_process(pid_t pid);

void handle_signal(int signum);

void list_jobs();

void bg();

void fg();

char *get_current_dir_name(void);

// Linked list to store stopped processes
typedef struct ProcessNode 
{
    pid_t pid;
    char command[50];
    struct ProcessNode *next;
} ProcessNode;
extern ProcessNode *stopped_processes;
extern pid_t foreground_pid ; 
extern char foreground_command[100]; // Track foreground process

#endif