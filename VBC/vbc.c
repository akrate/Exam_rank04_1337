#include <stdio.h>
#include <ctype.h>

const char *input;
int error = 0;


int sum();
int pro();

int fact()
{
    if(!*input)
        return(printf("Unexpected end of input\n"), error = 1, 1);
    if(isdigit(*input))
        return (*input++ - '0');
    if(*input == '(')
    {
        input++;
        int res = sum();
        if(error == 1)
            return 1;
        if(*input != ')')
        {
            if(!*input)
                return(printf("Unexpected end of input\n"), error = 1, 1);
            else
                return(printf("Unexpected token '%c'\n", *input),error = 1, 1);            
        }
        input++;
        return res;
    }
    return(printf("Unexpected token '%c'\n", *input),error = 1, 1);
}

int sum()
{
    int res = pro();
    if(error == 1)
        return 1;
    while (*input == '+')
    {
        input++;
        int res1 = pro();
        if(error == 1)
            return 1;
        res += res1;
    }
    return res;
}
int pro()
{
    
    int res = fact();
    if(error == 1)
        return 1;
    while (*input == '*')
    {
        input++;
        int res1 = fact();
        if(error == 1)
            return 1;
        res *= res1;
    }
    return res;
}

int main(int ac, char **av)
{
    if(ac != 2)
        return 1;
    input = av[1];
    if(!*input)
        return(printf("Unexpected end of input\n"), 1);
    int res = sum();
    if(error == 1)
        return 1;
    if(*input)
        return(printf("Unexpected token '%c'\n", *input),1);
    printf("%d",res);
    return 0;
}