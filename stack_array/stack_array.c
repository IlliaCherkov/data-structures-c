#include <stdbool.h>
#include <stdio.h>

// Max number of elements the stack can hold (size of the data array).
#define STACK_CAPACITY 5

/*
 * Stack on a fixed array.
 * top = number of elements AND index of the next free cell.
 * Empty: top == 0. Full: top == STACK_CAPACITY.
 * Top element lives in data[top - 1].
 */

typedef struct
{
  int data[STACK_CAPACITY];
  int top;
} Stack;

// Make the stack empty (top = 0). Call before any other function.
void stack_init(Stack *s)
{
  s->top = 0;
}

// Return true if the stack has no elements.
bool stack_is_empty(const Stack *s)
{
  return s->top == 0;
}

// Return true if no more elements fit.
bool stack_is_full(const Stack *s)
{
  return s->top == STACK_CAPACITY;
}

// Put value on top. Return false if the stack is full.
bool stack_push(Stack *s, int value)
{
  if (stack_is_full(s))
  {
    return false;
  }

  s->data[s->top] = value;
  s->top++;
  return true;
}

// Print elements from bottom to top.
void stack_print(const Stack *s)
{
  for (int i = 0; i <= s->top - 1; i++)
  {
    printf("%d\n", s->data[i]);
  }
}

// Remove the top element and store it in *out.
// Return false if the stack is empty (*out is not changed).
bool stack_pop(Stack *s, int *out)
{
  if (stack_is_empty(s))
  {
    return false;
  }

  s->top--;
  *out = s->data[s->top];
  return true;
}

// Like pop, but leaves the element on the stack.
bool stack_peek(const Stack *s, int *out)
{
  if (stack_is_empty(s))
  {
    return false;
  }

  *out = s->data[s->top - 1];
  return true;
}

int main(void)
{
  Stack f;
  stack_init(&f);

  stack_push(&f, 1);
  stack_push(&f, 2);
  stack_push(&f, 3);
  stack_push(&f, 4);
  stack_push(&f, 5);
  // stack_push(&f, 6);

  int value = 0;

  /*for (int i = 1; i <= 6; i++)
  {
    printf("push %d: %d\n", i, stack_push(&f, i));
  } */

  stack_print(&f);

  /*for (int i = 1; i <= 6; i++)
  {

    if (stack_pop(&f, &value))
    {
      printf("value :%d\n", value);
    }
    else
    {
      printf("This stack is empty.\n");
    }
  }*/

  stack_peek(&f, &value);
  printf("value :%d\n", value);
  stack_print(&f);

  bool full = stack_is_full(&f);

  if (full)
  {
    printf("Stack is full\n");
  }

  bool empty = stack_is_empty(&f);

  printf("stack is : %d\n", empty);
}
