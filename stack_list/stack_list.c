#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// One stack element: value and pointer to the element below it.
typedef struct Node
{
  int data;
  struct Node *next;
} Node;

// Allocate a node with value and next = NULL.
// Return NULL if malloc fails (caller decides what to do).
Node *create_node(int value)
{
  Node *new_node = malloc(sizeof(Node));
  if (new_node == NULL)
    return NULL;

  new_node->data = value;
  new_node->next = NULL;

  return new_node;
}

/*
 * Stack on a singly linked list.
 * top points to the top node; empty stack: top == NULL.
 * No capacity limit: push fails only when malloc fails.
 */
typedef struct
{
  Node *top;
} Stack;

// Make the stack empty (top = NULL). Call before any other function.
void stack_init(Stack *s)
{
  s->top = NULL;
}

// Return true if the stack has no elements.
bool stack_is_empty(const Stack *s)
{
  return s->top == NULL;
}

// Put value on top (insert at the head of the list).
// Return false if malloc fails.
bool stack_push(Stack *s, int value)
{
  Node *new_node = create_node(value);

  if (new_node == NULL)
  {
    return false;
  }

  new_node->next = s->top;
  s->top = new_node;
  return true;
}

// Print elements from top to bottom.
void stack_print(const Stack *s)
{
  Node *current = s->top;
  while (current != NULL)
  {
    printf("%d\n", current->data);
    current = current->next;
  }
}

// Free all nodes and make the stack empty (top = NULL).
void free_list(Stack *head)
{
  Node *current = head->top;
  while (current != NULL)
  {
    Node *next = current->next;
    free(current);
    current = next;
  }
  head->top = NULL;
}

// Remove the top node, store its value in *out and free it.
// Return false if the stack is empty (*out is not changed).
bool stack_pop(Stack *s, int *out)
{
  if (stack_is_empty(s))
  {
    return false;
  }

  Node *old = s->top;
  *out = old->data;
  s->top = old->next;
  free(old);
  return true;
}

// Like pop, but leaves the top node in place.
bool stack_peek(const Stack *s, int *out)
{
  if (stack_is_empty(s))
  {
    return false;
  }

  *out = s->top->data;
  return true;
}

int main(void)
{
  Stack f;
  stack_init(&f);

  stack_push(&f, 1);
  stack_push(&f, 2);
  stack_push(&f, 3);

  int peek_number;
  stack_peek(&f, &peek_number);

  printf("%d\n\n", peek_number);

  stack_print(&f);

  while (!stack_is_empty(&f))
  {
    int pop_number;

    stack_pop(&f, &pop_number);
    printf("\n");
    printf("Pop_number : %d\n", pop_number);
  }
  free_list(&f);
}