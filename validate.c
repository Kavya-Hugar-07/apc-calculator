/*
 * Input checks for operands and operators received from the command line.
 */
#include"apc.h"

// Makes sure both operands and the selected operation are supported.
int validate_inputs(int argc,char *argv[])
{
    if(valid(argv[1],argv[3])==FAILURE)
    {
        return FAILURE;
    }
    // Only operations implemented by the calculator are accepted.
    if(strcmp(argv[2],"+")==0 || strcmp(argv[2],"-")==0 || strcmp(argv[2],"/")==0 || strcmp(argv[2],"x")==0 || strcmp(argv[2],"%")==0 || strcmp(argv[2],"^")==0)
    {
        return SUCCESS;
    }
    return FAILURE;
}

// Checks optional signs and confirms that the remaining characters are digits.
int valid(char *str1,char *str2)
{
    if(str1[0]=='\0' || str2[0]=='\0')
    {
        return FAILURE;
    }

    // These indexes move independently through the two operand strings.
    int i=0,j=0;
    if(str1[0]=='-' || str2[0]=='-' || str1[0]=='+' || str2[0]=='+')
    {
        if(str1[0]=='-')
        {
            flag1=negative;
            i++;
        }
        if(str1[0]=='+')
        {
            flag1=positive;
            i++;
        }
        if(str2[0]=='-')
        {
            flag2=negative;
            j++;
        }
        if(str2[0]=='+')
        {
            flag2=positive;
            j++;
        }  
    }

    if(str1[i]=='\0' || str2[j]=='\0')
    {
        return FAILURE;
    }
    
    
    // After a possible sign, both operands must contain only digits.
    while(str1[i])
    {
        if(isdigit(str1[i]))
            i++;
        else
            return FAILURE;
        
    }
    while(str2[j])
    {
        if(isdigit(str2[j]))
            j++;
        else
            return FAILURE;
        
    }
    return SUCCESS;
}
