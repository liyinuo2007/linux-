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
    if(strchr(line,'\n')==NULL)
    {
        int c;
        while((c=getchar())!='\n'&&c!=EOF)
        {
            ;//丢掉超长行剩余部分
        }
    }
    remove_newline(line);
    return 0;
}

int parse_command(char *line,char *argv[],int max_args)//把一行命令拆成argv，返回参数个数
{
    int argc=0;
    char *p=line;
    while(*p!='\0')
    {
        while(*p==' '||*p=='\t')
        {
            p++;
        }
        if(*p=='\0')
        {
            break;
        }
        if(argc==max_args-1)
        {
            break;
        }
        argv[argc++]=p;
        while(*p!='\0'&&*p!=' '&&*p!='\t')
        {
            p++;
        }
        if(*p!='\0')
        {
            *p='\0';
            p++;
        }
    }
    argv[argc]=NULL;
    return argc;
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
        fprintf(stderr,"%s: command not found\n",argv[0]);
        _exit(127);
    }
    if(waitpid(pid,&status,0)==-1)//父进程等待子进程结束
    {
        perror("waitpid");
    }
}


int main()
{
    char line[MAX_LINE];
    char *argv[MAX_ARGS];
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
                int argc=parse_command(line,argv,MAX_ARGS);
                if(argc==0)
                {
                    continue;
                }
                execute_command(argv);
            }
        }
    }
    return 0;
}#include "myshell.h"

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
    int argc=0;
    char *p=line;
    while(*p!='\0')
    {
        while(*p==' '||*p=='\t')
        {
            p++;
        }
        if(*p=='\0')
        {
            break;
        }
        if(argc==max_args-1)
        {
            break;
        }
        argv[argc++]=p;
        while(*p!='\0'&&*p!=' '&&*p!='\t')
        {
            p++;
        }
        if(*p!='\0')
        {
            *p='\0';
            p++;
        }
    }
    argv[argc]=NULL;
    return argc;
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
    char *argv[MAX_ARGS];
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
                int argc=parse_command(line,argv,MAX_ARGS);
                if(argc==0)
                {
                    continue;
                }
                execute_command(argv);
            }
        }
    }
    return 0;
}
