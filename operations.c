/*
 * Arithmetic and linked-list helper functions for the calculator.
 * The arithmetic is done one decimal digit at a time.
 */
#include"apc.h"

// Builds one digit list for each operand and removes extra leading zeros.
void create_list(char *str1,char *str2,double_list **head1,double_list **tail1,double_list **head2,double_list **tail2)
{
    // Skip the sign character because only the magnitude is stored.
    int i=0;
    if(flag1)
        i++;
    for(;str1[i];i++)
    {
        if(insert_last(head1,tail1,(str1[i]-'0'))==FAILURE)
        {
            printf("Creating list was unsuccessfull!\n");
            return;
        }
    }
    printf("List 1 created\n");
    display_list(*head1);

    // Build the second operand in the same way.
    i=0;
    if(flag2)
        i++;
    for(;str2[i];i++)
    {
        if(insert_last(head2,tail2,(str2[i]-'0'))==FAILURE)
        {
            printf("Creating list was unsuccessfull!\n");
            return;
        }
    }
    printf("List 2 created\n");
    display_list(*head2);

    // Normalizing here keeps later comparisons based on the real magnitude.
    remove_zeros(head1,tail1);
    remove_zeros(head2,tail2);
}

// Adds from right to left, carrying into the next digit when needed.
int addition(double_list *tail1,double_list *tail2,double_list **result_head,double_list **result_tail)
{
    int carry=0,result=0;
    while(tail1!=NULL || tail2!=NULL)
    {
        if(tail1!=NULL && tail2!=NULL)
        {
            result=tail1->data + tail2->data + carry;
            tail1=tail1->prev;
            tail2=tail2->prev;
        }
        else if(tail1!=NULL && tail2==NULL)
        {
            result=tail1->data + carry;
            tail1=tail1->prev;
        }
        else if(tail1==NULL && tail2!=NULL)
        {
            result=tail2->data + carry;
            tail2=tail2->prev;
        }

        // Save the current digit and carry the tens place to the left.
        if(result>9)
        {
            if(insert_first(result_head,result_tail,result%10)==FAILURE)
            {
                return FAILURE;
            }
            carry=1;
        }
        else
        {
            carry=0;
            if(insert_first(result_head,result_tail,result)==FAILURE)
            {
                return FAILURE;
            }
        }
    }

    if(carry)
    {
        insert_first(result_head,result_tail,1);
    }

    remove_zeros(result_head,result_tail);
    return SUCCESS;
}

// Subtracts the second magnitude from the first using normal borrowing.
int subtraction(double_list *tail1,double_list*tail2,double_list **result_head,double_list **result_tail)
{
    int digit1,digit2,result=0,borrow=0;
    while(tail1!=NULL)
    {
        digit1=tail1->data-borrow;
        tail1=tail1->prev;
        if(tail2!=NULL)
        {
            digit2=tail2->data;
            tail2=tail2->prev;
        }
        else
        {
            digit2=0;
        }
        if(digit1<digit2)
        {
            digit1 += 10;
            borrow=1;
        }
        else
        {
            borrow=0;
        }

        result=digit1-digit2;

        if(insert_first(result_head,result_tail,result)==FAILURE)
        {
            return FAILURE;
        }
        
    }

    // A result such as 001 is cleaned to 1 before it is returned.
    remove_zeros(result_head,result_tail);
    return SUCCESS;
}

// Multiplies each digit and adds the shifted partial products together.
int multiplication(double_list *tail1,double_list *tail2,double_list **result_head,double_list **result_tail)
{
    int result=0,carry=0,count=0;
    double_list *temp_head1=NULL,*temp_tail1=NULL,*temp_head2=NULL,*temp_tail2=NULL,*res_head=NULL,*res_tail=NULL;
    double_list *backup=tail1;
    while(tail2!=NULL)
    {

        tail1=backup;
        carry=0;
        // Each move to the left adds another decimal-place shift.
        for(int i=0;i<count;i++)
        {
            insert_first(&temp_head2,&temp_tail2,0);
        }

        while(tail1!=NULL)
        {
            result=(tail1->data*tail2->data)+carry;
            insert_first(&temp_head2,&temp_tail2,result%10);
            carry=result/10;
            tail1=tail1->prev;
        }

        if(carry!=0)
        {
            insert_first(&temp_head2,&temp_tail2,carry);
        }
        if(temp_head1==NULL)        // The first partial product starts the total.
        {
            temp_head1=temp_head2;
            temp_tail1=temp_tail2;
            temp_head2=temp_tail2=NULL;
        }
        else
        {
            addition(temp_tail1,temp_tail2,&res_head,&res_tail);

            temp_head1=res_head;
            temp_tail1=res_tail;

            res_head=res_tail=NULL;
            temp_head2=temp_tail2=NULL;
        }
        tail2=tail2->prev;
        count++;
    }
    *result_head=temp_head1;
    *result_tail=temp_tail1;
    return SUCCESS;
}

// Uses repeated subtraction to build either a quotient or a remainder.
int division(double_list *head1,double_list *tail1,double_list *head2,double_list *tail2,double_list **result_head,double_list **result_tail,char oper)
{
    double_list *temp_head=NULL,*temp_tail=NULL;
    double_list *quotient_head=NULL,*quotient_tail=NULL,*one_head=NULL,*one_tail=NULL;

    insert_first(&quotient_head,&quotient_tail,0);
    insert_first(&one_head,&one_tail,1);

    while(compare_list(head1,head2)!=SMALLER)
    {
        // One subtraction lowers the remainder and increases the quotient by one.
        subtraction(tail1,tail2,&temp_head,&temp_tail);
        delete_list(&head1,&tail1);
        head1=temp_head;
        tail1=temp_tail;
        temp_head=temp_tail=NULL;

        addition(quotient_tail,one_tail,result_head,result_tail);
        delete_list(&quotient_head,&quotient_tail);
        quotient_head=*result_head;
        quotient_tail=*result_tail;
        *result_head=*result_tail=NULL;
    }

    if(oper=='/')
    {
        *result_head=quotient_head;
        *result_tail=quotient_tail;
        return SUCCESS;
    }
    else if(oper=='%')
    {
        *result_head=head1;
        *result_tail=tail1;
        return SUCCESS;
    }
}

// Repeatedly multiplies by the base while counting the exponent down to zero.
int power(double_list *head1,double_list *tail1,double_list *head2,double_list *tail2,double_list **result_head,double_list **result_tail)
{
    
    double_list *temp_head=NULL,*temp_tail=NULL;
    double_list *one_head=NULL,*one_tail=NULL,*res_h=NULL,*res_t=NULL;

    insert_first(&one_head,&one_tail,1);
    insert_first(&temp_head,&temp_tail,1);

    while(head2->data != 0)
    {
        multiplication(temp_tail,tail1,result_head,result_tail);
        delete_list(&temp_head,&temp_tail);
        temp_head=*result_head;
        temp_tail=*result_tail;
        *result_head=*result_tail=NULL;
       

        subtraction(tail2,one_tail,&res_h,&res_t);
        delete_list(&head2,&tail2);
        head2=res_h;
        tail2=res_t;
        res_h=res_t=NULL;
    }
    *result_head = temp_head;
    *result_tail = temp_tail;
    return SUCCESS;
}

// Prints the sign first, followed by every digit from left to right.
void display_list(double_list *head)
{
    if(head==NULL)
    {
        printf("List is empty!\n");
        return;
    }

    if(sign==negative)
        printf("-");
    while(head!=NULL)
    {
        printf("%d",head->data);
        head=head->next;
    }
    printf("\n");
}


// Adds a new digit at the end of a list.
int insert_last(double_list **head,double_list **tail,int data)
{
    double_list *new=malloc(sizeof(double_list));
    if(new==NULL)
    {
        printf("LIST CANNOT BE CREATED!\n");
        return FAILURE;
    }
    new->data=data;
    if(*head==NULL)
    {
        new->prev=NULL;
        new->next=NULL;
        *head=*tail=new;
        return SUCCESS;
    }
    new->next=NULL;
    new->prev=*tail;
    (*tail)->next=new;
    *tail=new;
    return SUCCESS;
}

// Adds a new digit at the beginning of a list.
int insert_first(double_list **head, double_list **tail, int data)
{
    double_list *new = malloc(sizeof(double_list));

    if(new == NULL)
    {
        printf("LIST CANNOT BE CREATED!\n");
        return FAILURE;
    }

    new->data = data;
    new->prev = NULL;

    // The first node becomes both the head and the tail.
    if(*head == NULL)
    {
        new->next = NULL;
        *head = *tail = new;
        return SUCCESS;
    }

    // Otherwise link the new node before the old head.
    new->next = *head;
    (*head)->prev = new;
    *head = new;

    return SUCCESS;
}

// Compares magnitudes by digit count first, then by individual digits.
int compare_list(double_list *list1,double_list *list2)
{
    int count1=0,count2=0;
    double_list *temp1=list1,*temp2=list2;
    while(list1!=NULL)
    {
        count1++;
        list1=list1->next;
    }
    while(list2!=NULL)
    {
        count2++;
        list2=list2->next;
    }

    if(count1>count2)
        return GREATER;
    else if(count2>count1)
        return SMALLER;

    else
    {
        // Equal-length numbers are decided by the first different digit.
        while(temp1!=NULL)
        {
            if(temp1->data > temp2->data)
            {
                return GREATER;
            }
            if(temp1->data < temp2->data)
            {
                return SMALLER;
            }
            temp1=temp1->next;
            temp2=temp2->next;
        }
        return EQUAL;
    }
}

// Removes leading zeros but keeps one node when the value itself is zero.
void remove_zeros(double_list **head,double_list **tail)
{
    if(*head==NULL)
    {
        return;
    }

    double_list *temp;
    while(*head!=NULL && (*head)->data==0)
    {
        temp=*head;
        (*head)=temp->next;
        if(*head!=NULL)
        {
            (*head)->prev=NULL;
        }
        free(temp);
    }

    if(*head==NULL)
    {
        insert_first(head,tail,0);
    }
    return;
}

// Frees every node and resets both ends of the list.
void delete_list(double_list ** head,double_list ** tail)
{
    if(*head==NULL)
    {
        return;
    }

    if(*head==*tail)
    {
        free(*head);
        *head=*tail=NULL;
        return;
    }

    double_list * temp=*head;
    while(*head!=NULL)
    {
        temp=*head;
        (*head)=(*head)->next;
        free(temp);
    }
    *tail=NULL;
    return;
}
