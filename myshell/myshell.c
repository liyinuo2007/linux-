#include "myshell.h"

void remove_newline(char *line)//去掉换行符
{
    int len=strlen(line);
    if(len>0) // 空字符串不用看
    {
        if(line[len-1]=='\n') // 最后一个字符是回车
        {
            line[len-1]='\0'; // 改成结束符，等于删掉它
        }
    }
}
int read_command(char *line,int size)//读取一行命令，返回0表示读到，-1表示输入结束
{
    printf("myshell>"); // 打印提示符
    fflush(stdout); // 马上显示出来

    if(fgets(line,size,stdin)==NULL) // 按 Ctrl-D 时读到结尾
    {
        return -1;
    }
    if(strchr(line,'\n')==NULL) // 没读到回车，说明这行太长
    {
        int c;
        while((c=getchar())!='\n'&&c!=EOF)
        {
            ;// 把剩下的字符读完丢掉
        }
    }
    remove_newline(line); // 去掉行尾的回车
    return 0;
}

int parse_command(char *line,char *argv[],int max_args)//把一行命令拆成argv，返回参数个数
{
    int argc=0;
    char *p=line;
    while(*p!='\0')
    {
        while(*p==' '||*p=='\t') // 跳过空格和 Tab
        {
            p++;
        }
        if(*p=='\0') // 到结尾了
        {
            break;
        }
        if(argc==max_args-1) // 参数快满了，留一个位置放 NULL
        {
            break;
        }
        argv[argc++]=p; // 记住这个参数从哪开始
        while(*p!='\0'&&*p!=' '&&*p!='\t') // 找到参数结尾
        {
            p++;
        }
        if(*p!='\0') // 不是结尾，说明碰到了空格或 Tab
        {
            *p='\0'; // 把分隔符改成结束符，切开参数
            p++; // 去下一个字符
        }
    }
    argv[argc]=NULL; // 最后放 NULL，execvp 要用
    return argc;
}

int parse_redirection(char *argv[],int argc,char **infile,char **outfile,int *append)
{
    int i,j=0;
    *infile=NULL;
    *outfile=NULL;
    *append=0;
    for(i=0;i<argc;i++)
    {
        if(strcmp(argv[i],"<")==0||
        strcmp(argv[i],">")==0||
        strcmp(argv[i],">>")==0)
        {
            if(i+1>=argc)
            {
                fprintf(stderr,"myshell: missing filename\n");
                return -1;
            }
            if(strcmp(argv[i],"<")==0)
            {
                *infile=argv[i+1];
            }
            else
            {
                *outfile=argv[i+1];
                *append=(strcmp(argv[i],">>")==0);
            }
            i++;
        }
        else
        {
            argv[j++]=argv[i];
        }
    }
    argv[j]=NULL;
    return j;
}

void execute_command(char *argv[],char *infile,char *outfile,int append)//执行命令
{
    pid_t pid;
    int status;
    pid=fork(); // 创建子进程
    if(pid<0) // 创建失败
    {
        perror("fork");
        return;
    }
    if(pid==0) // pid 是 0，说明在子进程里
    {
        if(infile!=NULL)
        {
            int fd=open(infile,O_RDONLY);
            if(fd==-1)
            {
                perror("open");
                _exit(1);
            }
            dup2(fd,STDIN_FILENO);
            close(fd);
        }
        if(outfile!=NULL)
        {
            int flags=O_WRONLY|O_CREAT|(append?O_APPEND:O_TRUNC);
            int fd=open(outfile,flags,0666);
            if(fd==-1)
            {
                perror("open");
                _exit(1);
            }
            dup2(fd,STDOUT_FILENO);
            close(fd);
        }
        execvp(argv[0],argv); // 运行命令
        // 只有运行失败才会走到下面
        fprintf(stderr,"%s: command not found\n",argv[0]);
        _exit(127); // 直接结束子进程
    }
    // 父进程在这里等子进程结束
    if(waitpid(pid,&status,0)==-1)
    {
        perror("waitpid");
    }
}

int change_directory(char *pathname)
{
    char old_pwd[PATH_MAX],new_pwd[PATH_MAX];
    if(getcwd(old_pwd,sizeof(old_pwd))==NULL) // 先记下现在在哪
    {
        perror("getcwd");
        return -1;
    }

    const char*target;
    if(pathname==NULL||strcmp(pathname,"~")==0) // 没参数或 ~：回家目录
    {
        target=getenv("HOME");
        if(target==NULL)
        {
            fprintf(stderr,"cd: HOME not set\n");
            return -1;
        }
    }
    else if(strcmp(pathname,"-")==0) // cd -：回上一个目录
    {
        target=getenv("OLDPWD");
        if(target==NULL)
        {
            fprintf(stderr,"cd: OLDPWD not set\n");
            return -1;
        }
    }
    else // 其他情况：去指定的目录
    { 
        target=pathname;     
    }
    
    if(chdir(target)<0) // 切换目录，失败就报错
    {
        perror("cd");
        return -1;
    }

    if(getcwd(new_pwd,sizeof(new_pwd))==NULL) // 切完再取一次新目录
    {
        perror("getcwd");
        return -1;
    }

    setenv("OLDPWD",old_pwd,1); // 记住旧目录，给 cd - 用
    setenv("PWD",new_pwd,1); // 记住新目录
    return 0;
}

int run_builtin(char *argv[],int argc)//判断是不是内置命令
{
    if(strcmp(argv[0],"cd")==0||strcmp(argv[0],"pwd")==0)
    {
                if(strcmp(argv[0],"cd")==0) // cd 要自己处理
                {
                    if(argc>2) // cd 只能带一个目录
                    {
                        fprintf(stderr,"cd: too many arguments\n");
                    }
                    else
                    {
                        change_directory(argc==2?argv[1]:NULL); // 在父进程里切目录
                    }
                }
                if(strcmp(argv[0],"pwd")==0)
                {
                    char buf[PATH_MAX];
                    if((getcwd(buf,sizeof(buf)))!=NULL)
                    {
                        printf("%s\n",buf);
                    }
                    else
                    {
                        perror("pwd");
                    }
                }
                return 1;
    }
    return 0;
}

int main()
{
    char *infile=NULL;
    char *outfile=NULL;
    int append=0;
    char line[MAX_LINE];
    char *argv[MAX_ARGS];
    while(1) // 一直循环读命令
    {
        if(read_command(line,MAX_LINE)==-1) // Ctrl-D 结束输入
        {
            printf("\n");
            break;
        }
        int argc=parse_command(line,argv,MAX_ARGS);
        if(argc==0)
        {
            continue;
        }
        if(strcmp(argv[0],"exit")==0)
        {
            if(argc>2)
            {
                fprintf(stderr,"exit: too many arguments\n");
                continue;
            }
            return argc==2?atoi(argv[1]):0;
        }
        argc=parse_redirection(argv,argc,&infile,&outfile,&append);
        if(argc==-1)
        {
            continue;
        }
        if(argc==0)
        {
            continue;
        }
        if(run_builtin(argv,argc))
        {
            continue;
        }
        execute_command(argv,infile,outfile,append);
    }
    return 0;
}