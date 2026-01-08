#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int picoshell(char **cmds[])
{
    int i = 0;
    int fd[2];
    int prevfd = -1;
    while (cmds[i])
    {
        if (cmds[i + 1] && pipe(fd) == -1)
            return 1;
        if(fork() == 0)
        {
            if (prevfd != -1)
            {
                dup2(prevfd,0);
                close(prevfd);
            }
            if (cmds[i + 1])
            {
                dup2(fd[1],1);
                close(fd[1]);
                close(fd[0]);
            }
            execvp(cmds[i][0],cmds[i]);
            exit(1);
        }
        if (prevfd != -1)
            close(prevfd);
        if (cmds[i + 1])
        {
            close(fd[1]);
            prevfd = fd[0];
        }
        i++;
    }
    while (wait(NULL) > 0)
        ;
    return 0;
}