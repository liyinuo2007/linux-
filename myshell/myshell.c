#include "shell.h"

int read_command(char *line,int size){
    printf("mysh>");
    fflush(stdout);

    if(fgets(line,size,stdin)==NULL){
        return -1;
    }
    remove_newline(line);
    return 0;
}