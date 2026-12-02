#define T_OPERATOR 100
#define T_PROCEDURE 101
#define T_INTEGER 102

#define T_OTHERS  500

#define T_Alguma_Coisa 120

#define T_ID 600

typedef struct {
    char *info;
} DATA;
 
typedef struct node {
    DATA data;
    struct node* prev;
} NODE;
 
void init(NODE** top);
NODE* push(NODE* top, DATA data);
DATA* top_of_stack(NODE *top);
NODE * push_from_other_stack(NODE *stack_to_push,NODE *stack_to_pop);
int is_empty(NODE* top);