#ifndef SHELL_H
#define SHELL_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

int read_line(char *line,int size); //读取一行命令，返回0表示读到，-1表示输入结束
int parse_args(char *line,char *argv[],int max_args);//把一行命令拆成argv，返回参数个数
void execute(char *argv[]);//执行命令
#endif