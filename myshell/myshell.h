#ifndef SHELL_H
#define SHELL_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/wait.h>
#include<sys/types.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

int read_command(char *line,int size)//读取一行命令，返回0表示读到，-1表示输入结束
{
    printf("myshell>");
    fflush(stdout);

    if(fgets(line,size,stdin)==NULL)
    {
        return -1;
    }
    remove_newline(line);
    return 0;
}
void remove_newline(char *line)//去掉换行符
{
    int len=strlen(line);
    if(len>0)
    {
        if(line[len-1]=='\n')
        {
            line[len-1]='\0';
        }
    }
}
int parse_command(char *line,char *argv[],int max_args);//把一行命令拆成argv，返回参数个数
int is_exit_command(const char *line)//判断是不是exit
{
    return strcmp(line,"exit");
}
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