#include "priority_queue.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "memcheck.h"

// Remember to replace all calls to malloc() and free() with
// my_malloc() and my_free() for grading purposes!

// Copy your lab3 code into the funcitons below


/*



Multiline comment here just to ensure you read the above.



*/

/**
 * @brief Compares if the integer pointed by a is greater than the one pointed
 * by b
 *
 * @param a
 * @param b
 * @return int >= 0 if a >= b else returns a negative value
 */
static int _cmp_int(const void* a, const void* b) {
    int x = *((int *)a);
  int y = *((int *)b);
  return x - y;
}

/**
 * A struct representing a node in a priority queue. Each node has a value and a
 * pointer to the next node in the queue.
 */
typedef struct _PQNode {
    void* a_value;
    struct _PQNode* next;
} PQNode;

/**
 * @brief Add a new node with a_value to the priority queue located at a_head
 * using the function cmp_fn to determine the ordering of the priority queue.
 *
 * @param a_head the head of the priority queue
 * @param a_value the value to be enqueued
 * @param cmp_fn a comparison function to determine the ordering of the priority
 * queue
 * @return PQNode*
 */
PQNode* pq_enqueue(PQNode** a_head, void* a_value,
                   int (*cmp_fn)(const void*, const void*)) 
    {
    PQNode* new_node = my_malloc(sizeof(PQNode));
    new_node->a_value = a_value;
    new_node->next = NULL;

    if (*a_head == NULL || cmp_fn == NULL ||
        cmp_fn(a_value, (*a_head)->a_value) < 0) {
        new_node->next = *a_head;
        *a_head = new_node;
        return *a_head;
    }

    //  walk to the end of list to find the position in the priority queue
    PQNode* prev = *a_head;
    while (prev->next != NULL && cmp_fn(a_value, prev->next->a_value) >= 0) {
        prev = prev->next;
    }

    new_node->next = prev->next;
    prev->next = new_node;

    return *a_head;
}
                   

/**
 * @brief Detach the head of the priority queue located at a_head and return it.
 *
 * @param a_head the head of the priority queue
 * @return PQNode*
 */
PQNode* pq_dequeue(PQNode** a_head) {
    PQNode* removed_PQNode = *a_head;

    if (removed_PQNode != NULL) {    
        *a_head = removed_PQNode->next;
        removed_PQNode->next = NULL;
    }

    return removed_PQNode;

}

/**
 * @brief Add a new node with value a_value to the top of the stack located at
 * stack.
 *
 * @param stack a pointer to the first node in the linked list
 * @param a_value the value to be pushed onto the stack
 * @return PQNode*
 */
PQNode* stack_push(PQNode** stack, void* a_value) {
    return pq_enqueue(stack, a_value, NULL);
}

/**
 * @brief Remove the top node from the stack located at stack and return it.
 *
 *
 * @param stack a pointer to the first node in the linked list
 * @return PQNode*
 */
PQNode* stack_pop(PQNode** stack) {
    return pq_dequeue(stack);
}

/**
 * @brief Deallocate all nodes in the linked list starting at a_head.
 *
 * @param a_head the head of the linked list
 */
void destroy_list(PQNode** a_head) {
    while (*a_head != NULL) {
        PQNode* node = pq_dequeue(a_head);
        my_free(node->a_value);
        my_free(node);
    }
    *a_head = NULL;
}