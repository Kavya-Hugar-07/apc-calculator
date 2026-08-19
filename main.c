/*
 * Name: Kavya S Hugar
 * Description: APC is a C-based calculator used to perform arithmetic operations on very large numbers using doubly linked lists.
                It supports addition, subtraction, multiplication, division, and power operations with positive and negative numbers.
                It also handles leading zeros and special cases like division by zero and 0⁰
 * Reads the command-line expression, chooses the operation, and prints
 * the final answer with the correct sign.
 */
#include"apc.h"

// These flags keep the operand signs separate from their digit lists.
int flag1=no_sign;
int flag2=no_sign;
int sign=positive;

// Program entry point. Expected input: number operator number.
int main(int argc,char *argv[])
{
    printf("-------------------------------------------------------------------------------------------\n%50s\n-------------------------------------------------------------------------------------------\n","APC CALCULATOR");
    
    // The calculator needs exactly three values after the program name.
    if(argc<4 || argc>4)
    {
        printf("Enter appropriate inputs!\n");
        return 0;
    }
    if(validate_inputs(argc,argv)==FAILURE)
    {
        printf("Enter correct operation and operands!\n");
        return 0;
    }

    // Store the two operands as digit lists before doing any arithmetic.
    double_list *head1=NULL,*tail1=NULL,*head2=NULL,*tail2=NULL,*result_head=NULL,*result_tail=NULL;
    create_list(argv[1],argv[3],&head1,&tail1,&head2,&tail2);

    printf("flag1--->%d flag2--->%d\n",flag1,flag2);

    char operation=argv[2][0];
    switch(operation)
    {
        case '+': 
            // Same signs are added. Different signs are handled as subtraction.
            if(flag1==negative && flag2==negative || (flag1==no_sign || flag1==positive) && (flag2==no_sign || flag2==positive))
            {
                addition(tail1,tail2,&result_head,&result_tail);
                if(flag1==negative)
                    sign=negative;
            }
            else
            {
                if(compare_list(head1,head2)==GREATER)      //list 1 is large number
                {
                    sign=flag1;
                    subtraction(tail1,tail2,&result_head,&result_tail);
                }
                else if(compare_list(head1,head2)==SMALLER)                                    // list 2 is larger number
                {
                    sign=flag2;
                    subtraction(tail2,tail1,&result_head,&result_tail);
                }
                else
                {
                    subtraction(tail1,tail2,&result_head,&result_tail);
                }
            }
            printf("Addition of %s and %s is : ",argv[1],argv[3]);
            display_list(result_head);
            break;

        case '-': 
            // Compare magnitudes first so subtraction always starts with the larger one.
            if(((flag1==positive || flag1==no_sign) && (flag2==positive || flag2==no_sign))|| (flag1==negative && flag2==negative))
            {
                if(compare_list(head1,head2)==GREATER)
                {
                    subtraction(tail1,tail2,&result_head,&result_tail);
                    sign=flag1;
                }
                else if(compare_list(head1,head2)==SMALLER)
                {
                    subtraction(tail2,tail1,&result_head,&result_tail);
                    if(flag1==positive||flag1==no_sign)
                        sign=negative;
                }
                else
                {
                    subtraction(tail1,tail2,&result_head,&result_tail);
                }
            }
            else
            {
                addition(tail1,tail2,&result_head,&result_tail);
                sign=flag1;
            }
            
            printf("Subtraction of %s and %s is : ",argv[1],argv[3]);
            display_list(result_head);
            break;

        case 'x': 
            // Zero and one can be handled without running full multiplication.
            if(head1->data==0 || head2->data==0)
            {
                printf("Product of %s and %s is: 0\n",argv[1],argv[3]);
                return 0;
            }
            if(head1==tail1)
            {
                if(head1->data==1)
                {
                    printf("Product of %s and %s is: ",argv[1],argv[3]);
                    if((flag1 == negative && flag2 != negative) || (flag1 != negative && flag2 == negative))          // one of the number have -ve sign
                    {
                        printf("-");
                    }
                    display_list(head2);
                    return 0;
                }
            }
            if(head2==tail2)
            {
                if(head2->data==1)
                {
                    printf("Product of %s and %s is: ",argv[1],argv[3]);
                    if((flag1 == negative && flag2 != negative) || (flag1 != negative && flag2 == negative))          // one of the number have -ve sign
                    {
                        printf("-");
                    }
                    display_list(head1);
                    return 0;
                }
            }

            multiplication(tail1,tail2,&result_head,&result_tail);
            if((flag1 == negative && flag2 != negative) || (flag1 != negative && flag2 == negative))          // one of the number have -ve sign
            {
                sign=negative;
            }
            printf("Product of %s and %s is: ",argv[1],argv[3]);
            display_list(result_head);
            break;

        case '/': 
            // Division returns only the whole-number quotient.
            if(head2->data==0)
            {
                printf("Division by 0 is NOT DEFINED\n");
                return 0;
            }
            else if(head1->data==0)
            {
                printf("Division of %s and %s is : 0\n",argv[1],argv[3]);
                return 0;
            }
            if(compare_list(head1,head2)==GREATER)
            {
                division(head1,tail1,head2,tail2,&result_head,&result_tail,operation);
                if((flag1 == negative && flag2 != negative) || (flag1 != negative && flag2 == negative))          // one of the number have -ve sign
                    sign=negative;
                printf("Division of %s and %s is : ",argv[1],argv[3]);
                display_list(result_head);
            }
            else if(compare_list(head1,head2)==SMALLER)
            {
                printf("Division of %s and %s is : 0\n",argv[1],argv[3]);
                return 0;
            }
            else
            {
                
                printf("Division of %s and %s is : ",argv[1],argv[3]);
                if((flag1 == negative && flag2 != negative) || (flag1 != negative && flag2 == negative))          // one of the number have -ve sign
                {
                    printf("-");
                }
                printf("1\n");
                return 0;                
            }
            break;

        case '%': 
            // Modulus returns the remainder and keeps the first operand's sign.
            if(head2->data==0)
            {
                printf("Modulus of 0 is NOT DEFINED\n");
                return 0;
            }
            else if(head1->data==0)
            {
                printf("MODULUS of %s and %s is : 0\n",argv[1],argv[3]);
                return 0;
            }
            if(compare_list(head1,head2)==GREATER)
            {
                division(head1,tail1,head2,tail2,&result_head,&result_tail,operation);
                sign=flag1;
                printf("Modulus of %s and %s is : ",argv[1],argv[3]);
                display_list(result_head);
            }
            else if(compare_list(head1,head2)==SMALLER)
            {
                printf("Modulus of %s and %s is : ",argv[1],argv[3]);
                if(flag1==negative)
                {
                    printf("-");
                }
                display_list(head1);
                return 0;
            }
            else
            {
                
                printf("Modulus of %s and %s is : 0\n",argv[1],argv[3]);
                return 0;                
            }
            break;

        case '^':
            // Deal with zero and negative exponents before repeated multiplication.
            if(head1->data == 0)
            {
                if(head2->data ==0)          // Zero to the power zero is undefined.
                {
                    printf("0 to the power 0 is NOT DEFINED\n");
                    return 0;
                }
                if(flag2==negative)          // Zero cannot be raised to a negative power.
                {
                    printf("%s to the power %s is NOT DEFINED\n",argv[1],argv[3]);
                    return 0;
                }
                printf("%s to the power %s is: 0\n",argv[1],argv[3]);
                return 0;
            }
            if(head2->data == 0)        // Any nonzero number to power zero is one.
            {
                printf("%s to the power %s is: 1\n",argv[1],argv[3]);
                return 0;
            }
            if(flag2==negative)          // Integer output cannot represent a fraction here.
            {
                printf("%s to the power %s is: 0\n",argv[1],argv[3]);
                return 0;
            }


            if(flag1==negative)
            {
                // A negative base stays negative only for an odd exponent.
                if(tail2->data % 2 !=0)
                {
                    sign=negative;
                }
            }
            power(head1,tail1,head2,tail2,&result_head,&result_tail);
            
            printf("%s to the power %s is: ",argv[1],argv[3]);
            display_list(result_head);
            break;
    }
}
