# data-structures-c

Classic linear data structures written from scratch in C: singly and doubly linked lists, stacks, a queue and a ring buffer.

Each file is a standalone program with its own `main()` that exercises the structure, including edge cases: an empty structure, a full buffer, removing the last node.

## Contents

| Structure | File | Notes |
|---|---|---|
| Singly linked list | `singly_linked_list/singly_linked_list.c` | prepend, append, search, get_at, delete, sorted insert, reverse |
| Doubly linked list | `doubly_linked_list/doubly_linked_list.c` | `List {head, tail, size}`: push front/back, delete a given node, print both ways |
| Stack on an array | `stack_array/stack_array.c` | fixed capacity; push, pop and peek return `bool` |
| Stack on a linked list | `stack_list/stack_list.c` | the top of the stack is the head of the list |
| Balanced brackets | `bracket_checker/bracket_checker.c` | uses the list stack; same problem as LeetCode 20 |
| Queue on a linked list | `queue_list/queue_list.c` | `head` and `tail` pointers, FIFO |
| Ring buffer | `ring_buffer/ring_buffer.c` | fixed array, no `malloc`, indices wrap around with `%` |

## Build and run

Each file builds on its own:

```bash
gcc -Wall -Wextra -g -fsanitize=address stack_array/stack_array.c -o stack_array
./stack_array
```

Every file compiles without warnings under `-Wall -Wextra` and runs clean under AddressSanitizer: no leaks, no invalid memory access.

## Time complexity

n is the number of elements in the structure (for `is_balanced`, the length of the input string). All values are for the worst case.

### Singly linked list

| Function | Time | Why |
|---|---|---|
| `prepend` | O(1) | No loop: a few pointer assignments, however long the list is. |
| `append` (no tail pointer) | O(n) | Walks from `head` to the last node before attaching the new one. |
| `list_length` | O(n) | One pass over every node, from `head` to `NULL`. |
| `search` | O(n) | Can stop early, but in the worst case the value is last or missing, so every node is visited. |
| `get_at` | O(n) | Walks i nodes from `head`; in the worst case i is the last index. |
| `delete_first` | O(1) | No loop: `head` moves to the second node and the old one is freed. |
| `delete_value` | O(n) | The node has to be found first; in the worst case the value is last or missing. |
| `insert_sorted` | O(n) | Walks to the right position; in the worst case the new value is the largest. |
| `reverse_list` | O(n) | One pass, flipping each node's `next` pointer. |
| `free_list` | O(n) | One pass, freeing each node. |

### Doubly linked list

| Function | Time | Why |
|---|---|---|
| `push_back` (with tail) | O(1) | `tail` already points to the last node: the new node is attached after it and `tail` moves to it. |
| `delete_node` (node pointer given) | O(1) | `prev` gives both neighbours at once: they are linked around the node and the node is freed. |

### Stack

| Function | Time | Why |
|---|---|---|
| `push` (array) | O(1) | The value goes straight to the top cell. |
| `pop` (array) | O(1) | `top` steps back by one; no loop. |
| `push` (list) | O(1) | `top` is known, so the new node is linked in front of it in a couple of steps. |
| `pop` (list) | O(1) | Only `top` is touched; the size of the rest of the stack does not matter. |

### Queue

| Function | Time | Why |
|---|---|---|
| `enqueue` (with tail) | O(1) | The new node is attached after `tail`; no need to walk the list. |
| `dequeue` | O(1) | The head node is removed in a couple of steps. |
| `enqueue` without a tail pointer | O(n) | It would have to walk the whole list to find the last node. |

### Ring buffer

| Function | Time | Why |
|---|---|---|
| `rb_put` | O(1) | Writes at `tail`, then `tail = (tail + 1) % RB_CAPACITY`. |
| `rb_get` | O(1) | Reads at `head`, then `head = (head + 1) % RB_CAPACITY`. |
| `rb_print` | O(n) | The loop runs `count` times, once per stored element. |

### Balanced brackets

| Function | Time | Memory | Why |
|---|---|---|---|
| `is_balanced` | O(n) | O(n) | One pass over the string; each opening bracket is pushed once and popped at most once, so at most 2n stack operations. In the worst case (`((((`) every character ends up on the stack. |

## Array vs linked list

| Operation | Array | Linked list | Why |
|---|---|---|---|
| Access element i | O(1) | O(n) | Array: the address is computed directly (`arr + i`). List: walk i nodes from `head`. |
| Insert at the front | O(n) | O(1) | Array: every element shifts one cell to the right (a full array must also be reallocated). List: the new node points to the old head. |