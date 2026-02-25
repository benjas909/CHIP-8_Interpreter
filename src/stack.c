#include <stdio.h>
#include <stdbool.h>

#define STACKSIZE 16

typedef struct {
  int arr[STACKSIZE];
  int top;
} Stack;

void initialize(Stack *stack) {
  stack->top = -1;
}

bool isEmpty(Stack *stack) {
  return stack->top == -1;
}

bool isFull(Stack *stack) {
  return stack->top >= STACKSIZE - 1;
}

void push(Stack *stack, int value) {
  if (isFull(stack)) {
    printf("Stack Overflow.\n");
    return;
  }
  stack->arr[++stack->top] = value;
  printf("Pushed %d onto the stack.\n", value);
}

int pop(Stack *stack) {
  if (isEmpty(stack)) {
    printf("Nothing to pop, stack empty.\n");
    return -1;
  }
  int popped = stack->arr[stack->top];
  stack->top--;
  printf("Popped %d from the stack.\n", popped);
  return popped;
}

int peek(Stack *stack){
  if (isEmpty(stack)) {
    printf("Nothing to see here big man, shit's empty.\n");
    return -1;
  }
  return stack->arr[stack->top];
}