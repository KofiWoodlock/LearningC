/* Stack data structure implementation in C */

#include <stdio.h>
#include <stdlib.h>

void init_stack(void); 
void destroy_stack(void); 
int pop(void);
void push(int word);
int top(void);
int size(void);
void resize(void);
void shrink(void);
void print_stack(void);

#define DEFAULT_SIZE 16

size_t no_of_words = 0;
size_t stack_size = DEFAULT_SIZE;
/* Pointer to the start of the integer stack */
int *stack;

int main(int argc, char const *argv[])
{
    init_stack();
    push(1);
    push(2);
    push(3);
    push(4);
    push(5);
    push(6);
    printf("Current stack contents: \n");
    print_stack();

    push(7);
    push(8);
    push(9);
    push(10);
    push(11);
    push(12);

    printf("Nearly full! \n");
    print_stack();
    push(13);
    push(14);
    push(15);

    printf("Before stack resizes: \n");
    print_stack();

    push(16);
    push(17);
    printf("After stack resizes: \n");
    print_stack();

    return 0;
}


/* Removes and returns the top element of the stack */
int pop()
{
    if (no_of_words < stack_size / 2 && no_of_words > DEFAULT_SIZE)
        shrink();
    int removed = stack[no_of_words - 1];
    no_of_words -= 1;
    return removed;
}

/* Pushes an element to the top of the stack */
void push(int word) 
{
    if (stack == NULL)
    {
        printf("Error. Failed to allocate memory for stack.\n");
        exit(1);
    }
    if (no_of_words == stack_size)
        resize();
    stack[no_of_words] = word; 
    no_of_words += 1; 
}

/* Returns the word on the top of the stack without removal */
int top() { return (int) stack[no_of_words - 1]; }
/* Returns the number of elements in the stack */
int size() { return no_of_words; }

/* Halfs the capacity of the stack */
void shrink()
{
    stack_size /= 2;
    int *new_stack = malloc(sizeof(int) * stack_size);
    for (size_t i = 0; i < no_of_words; i++)
    {
        new_stack[i] = stack[i];
    } 
    free(stack);
    stack = new_stack;
}
/* Doubles capacity of the stack */
void resize()
{
    stack_size *= 2;
    stack = realloc(stack, sizeof(int) * stack_size);
}

/* Prints the contents on the stack */
void print_stack() 
{
    printf("[ ");
    for (size_t i = 0; i < no_of_words; i++) {
        printf("%d, ", stack[i]);
    } 
    for (size_t i = no_of_words; i < stack_size; i++)
    {
        printf("_, ");
    } 
    printf("]\n");
    
}

/* Initialises stack */
void init_stack() { stack = malloc(sizeof(int) * DEFAULT_SIZE); }
/* Frees the memory of the allocated stack */
void destroy_stack() { free(stack); }
