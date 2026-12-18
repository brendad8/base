
#pragma once

/***************************************************************************
 *          DEFINES
 ***************************************************************************/

#define DLL_PUSH_BACK_NP(first, last, node, next, prev)                    \
    ((first) == NULL ?                                                     \
    ((first) = (last) = (node), (node)->next = (node)->prev = NULL) :      \
    ((last)->next = (node), (node)->prev = (last),                         \
    (last) = (node), (node)->next = NULL))

#define DLL_PUSH_FRONT_NP(first, last, node, next, prev)                   \
    DLL_PUSH_BACK_NP(last, first, node, prev, next)

#define DLL_INSERT_AFTER_NP(first, last, ref_node, node, next, prev)       \
    (((last) == (ref_node)) ?                                              \
    DLL_PUSH_BACK_NP(first, last, node, next, prev) :                      \
    ((node)->prev = (ref_node), (node)->next = (ref_node)->next,           \
    (ref_node)->next->prev = (node), (ref_node)->next = (node)))

#define DLL_INSERT_BEFORE_NP(first, last, ref_node, node, next, prev)      \
    DLL_INSERT_AFTER_NP(last, first, ref_node, node, prev, next)

#define DLL_REMOVE_FIRST_NP(first, last, next, prev)                       \
    (((first) == (last)) ?                                                 \
    (first) = (last) = NULL :                                              \
    ((first) = (first)->next, (first)->prev = NULL))

#define DLL_REMOVE_LAST_NP(first, last, next, prev)                        \
    DLL_REMOVE_FIRST_NP(last, first, prev, next)

#define DLL_REMOVE_NP(first, last, node, next, prev)                       \
    (((first) == (node)) ?                                                 \
    DLL_REMOVE_FIRST_NP(first, last, next, prev) :                         \
    ((last) == (node)) ?                                                   \
    DLL_REMOVE_LAST_NP(first, last, next, prev) :                          \
    ((node)->next->prev = (node)->prev,                                    \
    (node)->prev->next = (node)->next))

#define DLL_PUSH_BACK(first, last, node)                                   \
    DLL_PUSH_BACK_NP(first, last, node, next, prev)

#define DLL_PUSH_FRONT(first, last, node)                                  \
    DLL_PUSH_FRONT_NP(first, last, node, next, prev)

#define DLL_INSERT_AFTER(first, last, ref_node, node)                      \
    DLL_INSERT_AFTER_NP(first, last, ref_node, node, next, prev)

#define DLL_INSERT_BEFORE(first, last, ref_node, node)                     \
    DLL_INSERT_BEFORE_NP(first, last, ref_node, node, next, prev)

#define DLL_REMOVE(first, last, node)                                      \
    DLL_REMOVE_NP(first, last, node, next, prev)

#define DLL_REMOVE_FIRST(first, last)                                      \
    DLL_REMOVE_FIRST_NP(first, last, next, prev)

#define DLL_REMOVE_LAST(first, last)                                       \
    DLL_REMOVE_LAST_NP(first, last, next, prev)


#define SLL_STACK_PUSH_N(first, node, next)                                \
    ((node)->next = (first), (first) = (node))                             
                                                                           
#define SLL_STACK_POP_N(first, next)                                       \
    ((first) = (first)->next)                                              
                                                                           
#define SLL_STACK_PUSH(first, node)                                        \
    SLL_STACK_PUSH_N(first, node, next)                                    
                                                                           
#define SLL_STACK_POP(first)                                               \
    SLL_STACK_POP_N(first, next)                                           

    
#define SLL_QUEUE_PUSH_N(first, last, node, next)                          \
    ((first) == NULL ?                                                     \
    ((first) = (last) = (node), (node)->next = NULL) :                     \
    ((last)->next = (node), (last) = (node), (node)->next = NULL))

#define SLL_QUEUE_POP_N(first, last, next)                                 \
    ((first) == (last) ?                                                   \
    (first) = (last) = NULL :                                              \
    ((first) = (first)->next)

#define SLL_QUEUE_PUSH(first, last, node)                                  \
    SLL_QUEUE_PUSH_N(first, last, node, next)                              
                                                                           
#define SLL_QUEUE_POP(first, last)                                         \
    SLL_QUEUE_POP_N(first, last, next)
