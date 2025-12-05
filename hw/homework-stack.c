#include <stdio.h>
#include <stdlib.h>

struct Node {
    int value;
    struct Node *next;
};

struct Stack {
    struct Node *top;
    int size;
};

//the way stack works: top -> [Node A] -> [Node B] -> [Node C] -> NULL

/* Initialize an empty stack */
void init_stack(struct Stack *s) {
    /* TODO: implement */
    s -> top = NULL;
    s -> size = 0;
    
}

/* Return 1 if empty, 0 otherwise */
int is_empty(struct Stack *s) {
    /* TODO: implement */
    if (s -> size == 0){
        return 1;
    }
    return 0;
}

/* Return the number of elements in the stack */
int size(struct Stack *s) {
    /* TODO: implement */
    return s -> size;
}

/* Return the top element without removing it */
int peek(struct Stack *s) {
    /* TODO: implement */
    if (s -> top == NULL){
        printf("Error: Empty stack\n"); // empty stack, can't peek
        return 0;
    }
    return s -> top -> value;  
}

/* Push a value onto the stack */
void push(struct Stack *s, int value) {
    /* TODO: implement */
    struct Node * new = malloc(sizeof(struct Node)); //declare a pointer new, allocate memory
    if (new == NULL){
        printf("Error: Allocation failed\n"); //Allocation fails, error message and stack unchanged
        return;
    }
    new -> value = value; 
    new -> next = s -> top; //point to the original top
    s -> top = new; //update the new top
    s -> size ++;
}

/* Pop a value from the stack */
int pop(struct Stack *s) {
    /* TODO: implement */
    if (s -> top == NULL){
        printf("Error: Empty stack\n"); // empty stack; can't pop
        return 0;
    }
    struct Node * popped;
    int popped_value;
    popped = s -> top; // get the popped node
    popped_value = popped -> value; // get the value to return
    s -> top = s -> top -> next; //update the top pointer
    s -> size --;
    free(popped); //release the space for popped node
    return popped_value;
}

/* List all values in the stack */
void list(struct Stack *s) {
    /* TODO: implement */
    struct Node *cur = s -> top; //need a variable cur here to prevent pointer top moving
    while (cur != NULL){
        printf("%d ", cur -> value);
        cur = cur -> next;
    }
    
}

/* Remove all elements and free memory */
void clear_stack(struct Stack *s) {
    /* TODO: implement */
    struct Node *cur = s -> top; //declare a new variable cur; initialze as the top
    while (cur != NULL){
        struct Node *next = cur -> next; //set next to be next node
        free(cur); //free current node
        cur = next;
    }
    s -> size = 0; //reset size
    s -> top = NULL; //reset top

}

int main(void) {
    struct Stack s;

    printf("--- Testing basic stack functions ---\n");
    init_stack(&s);
    printf("Initially empty? %d\n", is_empty(&s));
    printf("Initial size: %d\n", size(&s));

    printf("\nTesting push and peek\n");
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    printf("Size after pushes: %d\n", size(&s));
    printf("Top should be 30, peek gives: %d\n", peek(&s));
    printf("List should display '30 20 10'\n");
    list(&s);

    printf("\nTesting pop\n");
    printf("Pop: %d\n", pop(&s));
    printf("Pop: %d\n", pop(&s));
    printf("Pop: %d\n", pop(&s));
    printf("Pop on empty stack, should print error: %d\n", pop(&s));
    printf("Empty? %d\n", is_empty(&s));

    printf("\nTesting clear_stack\n");
    push(&s, 42);
    push(&s, 99);
    printf("Size before clear: %d\n", size(&s));
    clear_stack(&s);
    printf("Size after clear: %d\n", size(&s));
    printf("Empty after clear? %d\n", is_empty(&s));

    return 0;
}