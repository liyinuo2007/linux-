#include "myshell.h"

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

int parse_command(char *line,char *argv[],int max_args)//把一行命令拆成argv，返回参数个数
{
    
}
int is_exit_command(const char *line)//判断是不是exit
{
    return strcmp(line,"exit")==0;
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


int main()
{
    char line[MAX_LINE];
    while(1)
    {
        if(read_command(line,MAX_LINE)==-1)
        {
            printf("\n");
            break;
        }
        else
        {
            if(is_exit_command(line))
            {
                break;
            }
            else
            {
                printf("Your input : %s\n",line);
            }
        }
    }
    return 0;
}