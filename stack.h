#ifndef STACK_H
#define STACK_H

typedef void * STACK;

STACK stack_pop(STACK *stack);

void stack_insert(STACK *stack, int start, int end);

void destroy_stack(STACK *stack);

int is_empty(STACK stack);

int get_start(STACK stack);
int get_end(STACK stack);



#endif