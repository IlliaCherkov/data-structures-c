#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
  int data;
  struct Node *next;
} Node;

Node *create_node(int value)
{
  Node *new_node = malloc(sizeof(Node));
  if (new_node == NULL)
    exit(1);

  new_node->data = value;
  new_node->next = NULL;
  return new_node;
}

void free_list(Node **head)
{
  Node *current = *head;
  while (current != NULL)
  {
    Node *next = current->next;
    free(current);
    current = next;
  }
  *head = NULL;
}

void append(Node **head, int value)
{
  Node *new_node = create_node(value);

  if (*head == NULL)
  {
    *head = new_node;
    return;
  }

  Node *current = *head;
  while (current->next != NULL)
    current = current->next;

  current->next = new_node;
}

void print_list(Node *head)
{
  Node *current;
  current = head;

  while (current != NULL)
  {
    printf("%d\n", current->data);
    current = current->next;
  }
}
// task 1 return quantity of blocks.
int list_length(Node *head)
{
  Node *current;
  current = head;
  int count = 0;

  while (current != NULL)
  {
    count++;
    current = current->next;
  }
  return count;
}
// task 2 Return 1 if value is present or 0 if value is absent.
int search(Node *head, int value)
{
  Node *current;
  current = head;

  while (current != NULL)
  {

    if (current->data == value)
    {
      return 1;
    }
    current = current->next;
  }
  return 0;
}

// task 3 return address of block which has the max value
// or NULL for empty list.

Node *max_value(Node *head)
{
  Node *current;
  current = head;
  if (current == NULL)
    return NULL;
  Node *max;
  max = current;

  while (current != NULL)
  {

    if (current->data >= max->data)
    {
      max = current;
    }
    current = current->next;
  }

  return max;
}
// task 4 insert block to the front.

void prepend(Node **head, int value)
{
  Node *new_node = create_node(value);

  new_node->next = *head;
  *head = new_node;
}
// task 5 delete first block.
void delete_first(Node **head)
{
  if (*head == NULL)
    return;

  Node *current = *head;
  Node *next;
  next = current->next;
  free(current);
  *head = next;
}
// task 6 get the value from linked list and return 1 or 0;

int get_at(Node *head, int value, int *data)
{
  Node *current = head;
  int count = 0;
  while (count != value)
  {
    count++;
    if (current == NULL)
    {
      break;
    }
    current = current->next;
  }
  if (current == NULL)
  {
    return 0;
  }
  else
  {
    *data = current->data;

    return 1;
  }
}

// task 7 delete the block with the search value.

void delete_value(Node **head, int value)
{
  if (*head == NULL)
    return;

  Node *current = *head;

  if (current->data == value)
  {
    delete_first(head);
    return;
  }

  Node *next = current->next;
  while (next != NULL && next->data != value)
  {
    current = current->next;
    next = current->next;
  }
  if (next == NULL)
  {

    return;
  }
  else
  {
    current->next = next->next;
    free(next);
  }
}

// task 8 insert ascending sorted value 1-2-3-4-5.

void insert_sorted(Node **head, int value)
{
  Node *current = *head;
  if (*head == NULL || current->data > value)
  {
    prepend(head, value);
    return;
  }

  Node *next = current->next;
  while (next != NULL && next->data <= value)
  {
    current = current->next;
    next = current->next;
  }

  Node *new_node = create_node(value);
  new_node->next = next;
  current->next = new_node;
}

// task 9 reverse_list.

void reverse_list(Node **head)
{

  Node *current = *head;
  Node *prev = NULL;
  Node *next;

  while (current != NULL)
  {
    next = current->next;
    current->next = prev;
    prev = current;
    current = next;
  }
  *head = prev;
}

int main(void)
{

  /*int x = 3;
  int y = 7;
  int z = 1;
  int i = 5;
  //int t = 2;
  //int c = 3;
*/
  Node *f = NULL;

  insert_sorted(&f, 5);
  insert_sorted(&f, 1);
  insert_sorted(&f, 3);
  insert_sorted(&f, 9);
  insert_sorted(&f, 4);

  reverse_list(&f);
  /*
    append(&f, x);
    append(&f, y);
    append(&f, z);
    append(&f, i);
    */

  // prepend(&f, t);
  // prepend(&f, c);

  // delete_first(&f);

  // delete_value(&f, 3);

  // Node *max = max_value(f);

  print_list(f);

  // printf("Number of blocks : %d\n", list_length(f));

  // printf("Data inside : %d\n", search(f, -5));

  /* if (max == NULL)
   {
     printf("The list is empty.\n");
   }
   else
   {
     printf("max number : %d\n", max->data);
   }

   int result = 0;
   if (get_at(f, 2, &result) == 1)
   {
     printf("Result :%d\n", result);
   }
   else
   {
     printf("we don`t have such number=(\n");
   }
     */

  free_list(&f);
}