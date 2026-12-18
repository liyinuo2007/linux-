#ifndef SHELL_H
#define SHELL_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

int read_command(char *line,int size); //读取一行命令，返回0表示读到，-1表示输入结束
int parse_command(char *line,char *argv[],int max_args);//把一行命令拆成argv，返回参数个数
int is_exit_command(const char *line);//判断是不是exit
void execute_command(char *argv[])//执行命令
{
    pid_t pid;
    int status;
    pid=fork();
    if(pid<0)
    {
        perror("fork");
        return;
    }
    if(pid==0)
    {
        execvp(argv[0],argv);
        perror("execvp");
        _exit(127);
    }
    waitpid(pid,&status,0);//父进程等待子进程结束
}
#endif