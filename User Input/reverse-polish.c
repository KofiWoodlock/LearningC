/* 
The goal of this program is to build up incrementally a string expression 
parser and convert it into reverse polish notation. 

Some way to parse user input into a binary tree
Some way to traverse the tree to get reverse polish notation (post-order traversal)
*/

#include <stdio.h>
#include <stdbool.h>

#define MAX_INPUT 512



int getexpr(char expr[], int maxline);
bool isdelim(char c);
bool isnum(char c);
int precedence(char operator);
double convertrpn(char expr[]);
double chartofloat(char s[]);


int main(int argc, char const *argv[])
{
    return 0;
}

/* Returns the length of expression string or -1 if input was too large */
int getexpr(char expr[], int maxline)
{
    int c, i;
    i = 0;
    while (i < maxline && (c = getchar()) != '\n' && c != EOF) {
        expr[i++] = c;
    }
    expr[i] = '\0';
    if (i <= maxline) { return i;} 
    else {return -1;} 
}

/* Converts string s into it's double precision equivilant */
double chartofloat(char s[]) 
{
    double val, power;    
    int i, sign;

    /* Skip whitespaces */
    for (i = 0; isdelim(s[i]); i++)
        ;
    sign = (s[i] == '-') ? -1 : 1; 
    if (s[i] == '+' || s[i] == '-')
        i++;
    for (val = 0.0; isnum(s[i]); i++)
        val = 10.0 * val + s[i] - '0'; 
    if (s[i] == '.')
        i++;
    for (power = 1.0; isnum(s[i]); i++) {
        val = 10.0 * val + (s[i] - '0');
        power *= 10.0;
    }
    return sign * val / power;
}

/* Converts an expression into reverse polish (postfix) notation */
char *convertrpn(char expr[])
{

}

bool isdelim(char c) { return c == ' '; }
bool isnum(char c) { return (c >= '0' && c <= '9')? true : false; }
int precedence(char operator)
{
    if (operator == '+' || operator == '-')
    {
        return 1;
    }   
    if (operator == '*' || operator == '/')
    {
        return 2;
    }
    printf("Error invalid operator: %c", operator);
    return -1;
    
    
}