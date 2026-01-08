#include <unistd.h>
#include <stdlib.h>


int ret(int fd1, int fd2, char *file,char **av, int io)
{
    if(!fork())
    {
        dup2(fd1,io);
        close(fd1);
        close(fd2);
        execvp(file, av);
        exit(1);
    }
    close(fd1);
    return(fd2);
}

int ft_popen(char *file, char **av, char type)
{
    if(!file || !av || (type != 'r' && type != 'w'))
        return -1;
    int fds[2];
    if(pipe(fds) == -1)
        return 1;
    if(type == 'r')
        return(ret(fds[1],fds[0],file,av,STDOUT_FILENO));
    else if(type == 'w')
        return(ret(fds[0], fds[1], file, av, STDIN_FILENO));
    return -1;
}