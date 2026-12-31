#ifndef SHELL_H
#define SHELL_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/wait.h>
#include<sys/types.h>
#include<fcntl.h>

#define MAX_LINE 1024
#define MAX_ARGS 64
#define PATH_MAX 4096

void remove_newline(char *line);
int read_command(char *line,int size);
int parse_command(char *line,char *argv[],int max_args);
int run_builtin(char *argv[], int argc);
void execute_command(char *argv[],char *infile,char *outfile,int append);
int parse_redirection(char *argv[],int argc,char **infile,char **outfile,int *append);
int change_directory(char *pathname);
#endif