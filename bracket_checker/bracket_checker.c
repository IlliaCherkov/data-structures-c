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
    printf("%c", current->data);
    current = current->next;
  }
  printf("\n");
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

bool is_pair(int open, int close)
{
  return (open == '(' && close == ')') || (open == '[' && close == ']') ||
         (open == '{' && close == '}');
}

bool is_balanced(const char *s)
{
  Stack c;
  stack_init(&c);
  for (int i = 0; s[i] != '\0'; i++)
  {
    if (s[i] == '(' || s[i] == '{' || s[i] == '[')
    {
      stack_push(&c, s[i]);
    }
    else if ((s[i] == ')' || s[i] == '}' || s[i] == ']'))
    {
      if (stack_is_empty(&c))
      {
        return false;
      }
      int open;
      stack_pop(&c, &open);
      if (!is_pair(open, s[i]))
      {
        free_list(&c);
        return false;
      }
    }
  }
  bool result = stack_is_empty(&c);
  free_list(&c);
  return result;
}

int main(void)
{
  printf("%d\n",is_balanced("({[]})"));
  printf("%d\n",is_balanced("([)]"));
  printf("%d\n",is_balanced("(("));
  printf("%d\n",is_balanced("))"));
  printf("%d\n",is_balanced(""));
  
}