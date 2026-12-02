#include <stdio.h>
#include <stdlib.h>
#define FALSE  0
#define TRUE  1
#include "tokens.h"
 
void init(NODE** top) {/* set top of stack as empty */
    *top = NULL;
}
 
/* Returns new TOS
 * [In ] Current TOS
 * [In ] Data node to push
 */
NODE* push(NODE* top, DATA data) {
    NODE* tmp = (NODE*) malloc(sizeof (NODE));
    if (tmp == NULL) { // no memory available
        exit(0);
    }
    tmp->data = data;
    tmp->prev = top;
    top = tmp;
    return top;
}
 
/*  Returns new TOS
 * [In] TOS 
 * [Out] Data node to pop
 */
NODE* pop(NODE *top, DATA *element) {
    NODE* tmp = top;
    *element = top->data;
    top = top->prev;
    free(tmp);
    return top;
}
 
DATA* top_of_stack(NODE *top) {
    return &top->data;
}
 
NODE * push_from_other_stack(NODE *stack_to_push,NODE *stack_to_pop) {
    DATA elementBuf;
 
    //stack_to_push = top_of_stack(stack_to_pop);
    stack_to_pop = pop(stack_to_pop, &elementBuf);
    stack_to_push = push(stack_to_push, elementBuf);
 
    return stack_to_push;
}
 
/*
 * Return 1 if empty
 */
int is_empty(NODE* top) {
    return (top == NULL) ? 1 : 0;
}