#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define input_Max_size 1000                         // max input expression length
#define variable_Max_size 100                       // max variable name length
char **array;                                       // array to store all the variables
int cnt = 0;                                        // the length of the post-order expression
int sum = 0;                                        // the quantity of all the variables
int flag = 0;                                       // judge whether the variable already exists

/*define expression tree*/
struct expression_tree_node {
    struct expression_tree_node *left;            // left child
    struct expression_tree_node *right;           // right child
    char *s;                                      // expression data
};

/*define stack to contain characters*/
struct stack_char { 
    int top;
    int bottom;
    char **c;                                     // the variable is a string 
} *char_stack;

/*define stack to contain tree nodes*/
struct stack_tree {
    int top;
    int bottom; 
    struct expression_tree_node** t;
} *tree_stack;

/*whether the stack is empty*/
int isEmpty(struct stack_char *s) {
    if (s->top == s->bottom) return 1;                           // the stack is empty when buttom equals to top
    return 0;
}

/*push into stack*/
void stack_push(struct stack_char *s, char *ch) {
    s->c[++s->top] = ch;                                         // push generally
}

/*pop out of stack*/
char* stack_pop(struct stack_char *s) {
    return s->c[s->top--];                                       // return the top of the stack and top--
}   

/*translate inorder to postorder*/
char** in2Post(struct stack_char* s, char *in, int input_size) {
    int i,j;
    char **post = (char **)malloc(sizeof(char*) * input_size);
    for (i = 0; i < input_size; i++) post[i] = (char*)malloc(sizeof(char) * variable_Max_size);
    char *ch = (char *)malloc(sizeof(char) * variable_Max_size);
    char *p = (char *)malloc(sizeof(char) * variable_Max_size);
    cnt = 0;
    int len = 0;
    for (i = 0; i < input_size; i++) {
        len = 0;
        p = (char *)malloc(sizeof(char) * variable_Max_size);
        if (in[i] == '(') {
            p[len++] = in[i];
            p[len] = '\0';
            stack_push(s, p);                                       // push '('
        }
        else if (in[i] == ')') {
            while(!isEmpty(s) && s->c[s->top][0] != '(') {
                ch = stack_pop(s);
                post[cnt++] = ch;
            }
            stack_pop(s);                                            // pop '('
        }
        else if (in[i] == '+') {
            while(!isEmpty(s) && s->c[s->top][0] != '(') {
                ch = stack_pop(s);                       
                post[cnt++] = ch;
            }
            p[len++] = in[i];
            p[len] = '\0';
            stack_push(s, p);                                 // push '+' into stack
        }
        else if (in[i] == '*' || in[i] == '/') {
            while(!isEmpty(s) && (s->c[s->top][0] == '/' || s->c[s->top][0] == '*' || s->c[s->top][0] == '^')) {
                ch = stack_pop(s);
                post[cnt++] = ch;
            }
            p[len++] = in[i];
            p[len] = '\0';
            stack_push(s, p);                                 // push '*' or '/' into stack
        }
        else if (in[i] == '^') {
            while(!isEmpty(s) && s->c[s->top][0] == '^') {
                ch = stack_pop(s);
                post[cnt++] = ch;
            }
            p[len++] = in[i];
            p[len] = '\0';
            stack_push(s, p);                                // push '^' into stack
        }
        else {
            if (in[i] == '-') {
                if (in[i+1] >= '0' && in[i+1] <= '9') {         // if the input is negative
                    p[0] = in[i];
                    p[1] = in[i+1];
                    p[2] = '\0';
                    post[cnt++] = p;
                    i++;
                }
                else {
                    while(!isEmpty(s) && s->c[s->top][0] != '(') {   // the input isn't negative
                        ch = stack_pop(s);
                        post[cnt++] = ch;
                    }
                    p[len++] = in[i];
                    p[len] = '\0';
                    stack_push(s, p);
                }
            }
            else if (in[i] == 'l' && in[i+1] == 'n' && in[i+2] == '(') {
                while(in[i] != ')') {
                    if (in[i] == '(') p[len++] = '[';                               // change '(' to '[' to avoid conflict 
                    else p[len++] = in[i];
                    i++;
                }
                p[len++] = ']';                                                     // change ')' to ']' to avoid conflict
                p[len] = '\0';
                post[cnt++] = p;
                printf("%s\n", post[cnt]);
            }
            else if (in[i] == 'l' && in[i+1] == 'o' && in[i+2] == 'g' && in[i+3] == '(') {
                while(in[i] != ')') {
                    if (in[i] == '(') p[len++] = '[';                               // change '(' to '[' to avoid conflict
                    else p[len++] = in[i];
                    i++;
                }
                p[len++] = ']';                                                     // change ')' to ']' to avoid conflict
                p[len] = '\0';
                post[cnt++] = p;
            }
            else if (in[i] == 'c' && in[i+1] == 'o' && in[i+2] == 's' && in[i+3] == '(') {
                while(in[i] != ')') {
                    if (in[i] == '(') p[len++] = '[';                               // change '(' to '[' to avoid conflict
                    else p[len++] = in[i];
                    i++;
                }
                p[len++] = ']';                                                     // change ')' to ']' to avoid conflict
                p[len] = '\0';
                post[cnt++] = p;
            }
            else if (in[i] == 's' && in[i+1] == 'i' && in[i+2] == 'n' && in[i+3] == '(') {
                while(in[i] != ')') {
                    if (in[i] == '(') p[len++] = '[';                               // change '(' to '[' to avoid conflict
                    else p[len++] = in[i];
                    i++;
                }
                p[len++] = ']';                                                     // change ')' to ']' to avoid conflict
                p[len] = '\0';
                post[cnt++] = p;
            }
            else if (in[i] == 't' && in[i+1] == 'a' && in[i+2] == 'n' && in[i+3] == '(') {
                while(in[i] != ')') {
                    if (in[i] == '(') p[len++] = '[';                               // change '(' to '[' to avoid conflict
                    else p[len++] = in[i];
                    i++;
                }
                p[len++] = ']';                                                     // change ')' to ']' to avoid conflict
                p[len] = '\0';
                post[cnt++] = p;
            }
            else if (in[i] == 'p' && in[i+1] == 'o' && in[i+2] == 'w' && in[i+3] == '(') {
                while(in[i] != ')') {
                    if (in[i] == '(') p[len++] = '[';                               // change '(' to '[' to avoid conflict
                    else p[len++] = in[i];
                    i++;
                }
                p[len++] = ']';                                                     // change ')' to ']' to avoid conflict
                p[len] = '\0';
                post[cnt++] = p;
            }
            else if (in[i] == 'e' && in[i+1] == 'x' && in[i+2] == 'p' && in[i+3] == '(') {
                while(in[i] != ')') {
                    if (in[i] == '(') p[len++] = '[';                               // change '(' to '[' to avoid conflict
                    else p[len++] = in[i];
                    i++;
                }
                p[len++] = ']';                                                     // change ')' to ']' to avoid conflict
                p[len] = '\0';
                post[cnt++] = p;
            }
            else {
                while(((in[i] >= 'a' && in[i] <= 'z') || (in[i] >= '0' && in[i] <= '9')) && i < input_size) {
                    p[len++] = in[i];
                    i++;
                }
                p[len] = '\0';
                for (j = 0; j < sum; j++) {
                    if (!strcmp(array[j], p)) flag = 1;                         // the variable already exists
                }
                if (!flag) array[sum++] = p;                                    // add the variable into the array
                else flag = 0;                                                  // reset flag
                post[cnt++] = p;                                                // post expression expansion
                i--;
            }
        }
    }
    while(!isEmpty(s)) {                                                        // pop the remaining elements in the stack into post expression
        ch = stack_pop(s);
        post[cnt++] = ch;
    }
    return post;
}

struct expression_tree_node *BuildTree(struct stack_tree *t, char **post) {
    struct expression_tree_node *root, *temp;
    int i=0;
    while(i < cnt) {
        if (post[i][0] == '+' || (post[i][0] == '-' && post[i][1] == '\0') || post[i][0] == '*' || post[i][0] == '/' || post[i][0] == '^') {      // operators are the parents node
            temp = (struct expression_tree_node*)malloc(sizeof(struct expression_tree_node));  
            temp->s = post[i];
            temp->right = t->t[t->top--];
            temp->left = t->t[t->top--];
            t->t[++t->top] = temp;
            i++;
        }
        else {
            temp = (struct expression_tree_node *)malloc(sizeof(struct expression_tree_node));  // operands are the child nodes
            temp->s = post[i];
            temp->left = NULL;
            temp->right = NULL;
            t->t[++t->top] = temp;
            i++;
        }
    }

    root = t->t[t->top];
    return root;
}

char* inorder(struct expression_tree_node *t) {               // change the expression to inorder 
    char *re = (char*)malloc(sizeof(char) * 1000);
    strcpy(re, "\0");
    if(t == NULL) return re;
    strcat(re, inorder(t->left));                             // left child first
    strcat(re, t->s);                                         // root
    strcat(re, inorder(t->right));                            // right child last
    return re; 
}

char *mul(char *a, char *b) {                                 // f(x)*g(x)
    char *ans = (char *)malloc(sizeof(char) * 1000);
    strcpy(ans, "((");
    strcat(ans, a); strcat(ans, ")*"); strcat(ans, "("); strcat(ans, b); strcat(ans, "))");
    return ans;
}

char *autograd(struct expression_tree_node *t, char *s) {
    int i = 0, j;
    char *ch = (char*)malloc(sizeof(char) * 1000); strcpy(ch, '\0');
    char *temp = (char *)malloc(sizeof(char) * 1000); strcpy(temp, '\0');
    if (t->left == NULL && t->right == NULL) {
        if (!strcmp(t->s, s)) {strcpy(ch, "1"); return ch;}  // the character is the variable, then the grad would be 1   
        else {strcpy(ch, "0"); return ch;}                   // else the grad would be 0 
    }
    if (t->s[0] == '+') {                                    // grad(f(x)+g(x)) = grad(f(x)) + grad(g(x))
        strcpy(ch, "(");
        strcat(ch, autograd(t->left, s));   
    //    printf("%s\n", inorder(t));       
        strcat(ch, "+"); 
        strcat(ch, autograd(t->right, s));
        strcat(ch, ")");
    }
    if (t->s[0] == '-') {                                    // grad(f(x)-g(x))
        strcpy(ch, "(");
        strcat(ch, autograd(t->left, s));
        strcat(ch, "-");strcat(ch, "("); 
        strcat(ch, autograd(t->right, s));
        strcat(ch, "))"); 
    }
    if (t->s[0] == '*') {                                    // grad(f(x)*g(x))
        strcpy(ch, "(");
        strcat(ch, mul(autograd(t->left, s), inorder(t->right)));
        strcat(ch, "+"); 
        strcat(ch, mul(autograd(t->right, s), inorder(t->left)));
        strcat(ch, ")");
    }
    if (t->s[0] == '/') {                                    // grad(f(x)/g(x))
        strcpy(ch, "(("); 
        strcat(ch, mul(autograd(t->left, s), inorder(t->right)));
        strcat(ch, "-"); 
        strcat(ch, mul(autograd(t->right, s), inorder(t->left)));           
        strcat(ch, ")");strcat(ch, "/");strcat(ch, "("); 
        strcat(ch, mul(inorder(t->right), inorder(t->right)));
        strcat(ch, "))"); 
    }
    if (t->s[0] == '^') {                                    // grad(f(x)^g(x))
        strcpy(ch, "(("); strcat(ch, t->left->s); strcat(ch, "^"); strcat(ch, t->right->s); strcat(ch, ")"); strcat(ch, "*"); strcat(ch, "(");
        char *s_temp = (char *)malloc(sizeof(char) * 100); strcpy(s_temp, "ln["); strcat(s_temp, t->left->s); strcat(s_temp, "]");
        strcat(ch, mul(autograd(t->right, s), s_temp)); strcat(ch, "+");
        strcat(ch, mul(autograd(t->left, s), inorder(t->right))); strcat(ch, "/"); strcat(ch, "(");
        strcat(ch, t->left->s); strcat(ch, ")))"); 
    }
    return ch;
}

void dictOrder(char **s, int sum) {                                          // sort all the variables in dictionary order
    int i, j;
    char *temp = (char *)malloc(sizeof(char) * variable_Max_size);
    for (i = 0; i < sum; i++) {
        for (j = i+1; j < sum; j++) {                                        // similarly to bubble sort
            if (strcmp(s[i], s[j]) > 0) {
                strcpy(temp, s[i]);
                strcpy(s[i], s[j]);
                strcpy(s[j], temp);
            }
        }
    }
}

void simplify(char *s) {
    int i, sum_brackets = 0, m_sum_brackets = 0, j, k, flag_operand = 0, flag_bracket = 0, flag_change = 0;                   // flag_operand is used to detect whether there exists operands in ()
    i = 0;
    /*First method: reduce the redundant "()"*/
    while (s[i] != '\0') {
        if (s[i] == '(' && s[i+1] != '(') {
            if (s[i+1] == '+') {
                for (k = i+1; k < strlen(s); k++) s[k] = s[k+1];    // delete '+' in "(+" (special judge mentioned in the third method)
                continue;
            }
            flag_operand = 0;
            j = i+1;
            while(s[j] != ')') {
                if (s[j] == '+' || s[j] == '-' || s[j] == '*' || s[j] == '/' || s[j] == '^') flag_operand = 1;    // there exists operands
                j++;
            }
            if (!flag_operand) {
                for (k = j; k < strlen(s); k++) s[k] = s[k+1];       // delete ')'
                for (k = i; k < strlen(s); k++) s[k] = s[k+1];       // delete '('
            }
        }
        if (s[i] == '(' && s[i+1] == ')') {                          // delete "...(())..."
            for (k = i; k < strlen(s); k++) {
                if (k+2 >= strlen(s)) {s[k] = '\0'; break; }
                else s[k] = s[k+2];
            }
        }
        i++;
    }
    /*Second method: set (0*f(x)) to 0*/
    i = 0;
    while (s[i] != '\0') {
        if (s[i] == '0') {
            if ((s[i+1] == '*' || s[i+1] == '/' || s[i+1] == '^') && !(s[i-1] >= '0' && s[i-1] <= '9')) {    // "0*f(x)/g(x)^d(x)"
                j = i+2;                                  // loop from i+2
                sum_brackets = 0;                         // set sum of brackets to 0
                if (s[j] == '(') {                        // solve the "0*()"
                    while(s[j] == '(') { j++; sum_brackets++; }                 // find the brackets in the beginning of the expression after "*"
                    while(sum_brackets > 0) {                 // loop until the first bracket is matched
                        if (s[j] == ')') sum_brackets--;
                        if (s[j] == '(') sum_brackets++;      
                        j++;
                    }
                    while (s[j] == '*' || s[j] == '/' || s[j] == '^') {
                        j++; sum_brackets = 0;                         // set sum of brackets to 0
                        while(s[j] == '(') { j++; sum_brackets++; }                 // find the brackets in the beginning of the expression after "*"
                        while(sum_brackets > 0) {                 // loop until the first bracket is matched
                            if (s[j] == ')') sum_brackets--;
                            if (s[j] == '(') sum_brackets++;      
                            j++;
                        }
                    }
                    int gap = j - i - 1;
                    for (k = i+1; k < strlen(s); k++) {
                        if (k + gap >= strlen(s)) { s[k] = '\0'; break; }               // the end of the expression
                        else s[k] = s[k+gap];                                           // delete the string
                    }
                }
                else {                                               // "0*variables or numbers or functions"
                    m_sum_brackets = 0; sum_brackets = 0;            // set sum of two kinds of brackets to 0
                    while(s[j] != '+' && s[j] != '-' && sum_brackets >= 0) {              // loop until encountering '+' or '-' or encountering the last ')'
                        if (s[j] == '[') {                           // there exists functions
                            m_sum_brackets++;
                            while(m_sum_brackets > 0) {              // solve the functions
                                j++;
                                if (s[j] == '[') m_sum_brackets++;
                                if (s[j] == ']') m_sum_brackets--;
                            }
                        }
                        if (s[j] == '(') sum_brackets++;
                        if (s[j] == ')') {
                            sum_brackets--;
                            if (sum_brackets < 0) { break; }             // meet the last ')'
                        }
                        j++;
                    }
                //    while(s[j-1] == ')') j--;                          // ...(0*ln[x])+...
                    int gap = j - i - 1;
                    for (k = i+1; k < strlen(s); k++) {                       // loop over to delete variables or numbers or functions
                        if (k + gap >= strlen(s)) { s[k] = '\0'; break; }    // loop at the end of the expression
                        else s[k] = s[k+gap];
                    }
                }
            }
            if (s[i-1] == '*') {                                                    // "...*g(x)*f(x)*0"
                j = i-2;
                sum_brackets = 0;
                if (s[j] == ')') {
                    while(s[j] == ')') {
                        j--; sum_brackets++;
                    }
                    while(sum_brackets > 0) {
                        if (s[j] == '(') sum_brackets--;
                        if (s[j] == ')') sum_brackets++;
                        j--;
                    }
                    while (s[j] == '*' || s[j] == '/' || s[j] == '^') {
                        j--; sum_brackets = 0;                         // set sum of brackets to 0
                        while(s[j] == ')') { j--; sum_brackets++; }    // find the brackets in the beginning of the expression after "*"
                        while(sum_brackets > 0) {                      // loop until the first bracket is matched
                            if (s[j] == '(') sum_brackets--;
                            if (s[j] == ')') sum_brackets++;      
                            j--;
                        }
                    }
                    int gap = i - j - 1;
                    for (k = j+1; k < strlen(s) ; k++) {
                        if (k + gap >= strlen(s)) { s[k] = '\0'; break; }  // the end of the expression
                        else s[k] = s[k+gap];                              // delete the string
                    }
                }
                else {                                                   // variables or numbers or functions * 0
                    m_sum_brackets = 0; sum_brackets = 0;                 // set the sum of the two kinds of brackets to 0
                    while(s[j] != '+' && s[j] != '-' && sum_brackets >= 0) {                   // loop until encountering '+' or '-' or the last '('
                        if (s[j] == ']') {                                  // there exists functions
                            m_sum_brackets++;
                            while(m_sum_brackets > 0) {                      // loop to solve the functions
                                j--;
                                if (s[j] == '[') m_sum_brackets--;
                                if (s[j] == ']') m_sum_brackets++;
                            }
                        }
                        if (s[j] == ')') sum_brackets++;
                        if (s[j] == '(') {
                            sum_brackets--;
                            if (sum_brackets < 0) { break; }               // meet the last '('
                        }
                        j--;
                    }
                //    while(s[j+1] == '(') j++;                               // solve "(("
                    int gap = i - j - 1;
                    for (k = j+1; k < strlen(s); k++) {
                        if (k + gap >= strlen(s)) {s[k] = '\0'; break; }    // the end of the expression
                        else s[k] = s[k+gap];                               // delete the variables, numbers or functions
                    }
                }
            }
        }
        i++;
    }
    /*Third method: delete "+/-0" and "0+"*/
    i = 0;
    while(s[i] != '\0') {
        if ((s[i] == '+' && s[i+1] == '0') || (s[i] == '-' && s[i+1] == '0') || (s[i] == '0' && s[i+1] == '+')) {
            for (j = i; j < strlen(s); j++) {
                if (j + 2 >= strlen(s)) {s[j] = '\0'; break; }                        // the end of the expression
                else s[j] = s[j+2];
            }
        }
        i++;
    }
}

int main() {
    int i, j;
    /*initialize the array to store all the variables*/
    array = (char **)malloc(sizeof(char*) * input_Max_size);
    for (i = 0; i < input_Max_size; i++) array[i] = (char *)malloc(sizeof(char) * variable_Max_size);

    /*initialize the stack to store the characters*/
    char_stack = (struct stack_char*)malloc(sizeof(struct stack_char));
    char_stack->c = (char**)malloc(sizeof(char*) * input_Max_size);
    for (i = 0; i < input_Max_size; i++) char_stack->c[i] = (char *)malloc(sizeof(char) * variable_Max_size);
    char_stack->top = char_stack->bottom = 0;

    /*initialize the stack to store the tree nodes*/
    tree_stack = (struct stack_tree*)malloc(sizeof(struct stack_tree));
    tree_stack->t = (struct expression_tree_node**)malloc(sizeof(struct expression_tree_node*) * input_Max_size);
    for (i = 0; i < input_Max_size; i++) tree_stack->t[i] = (struct expression_tree_node *)malloc(sizeof(struct expression_tree_node) * variable_Max_size);
    tree_stack->top = tree_stack->bottom = 0;

    char input[input_Max_size];                                       // input expression (inorder)
    char temp[input_Max_size];                                        // temp array

    printf("please input your expression: \n");
    gets(input);
    int input_size = strlen(input);
    printf("input size is: %d\n", input_size);
    char** postOrder = in2Post(char_stack, input, input_size);      // expression (postorder)
    struct expression_tree_node *root = BuildTree(tree_stack, postOrder);
    printf("inorder expression is: %s\n", input);
    printf("postorder expression is: ");
    for (i = 0; i < cnt; i++) {
        printf("%s", postOrder[i]);
    }
    printf("\n");
    /*auto_grad for every variable*/
    char **arr = (char **)malloc(sizeof(char*) * input_Max_size);
    for (i = 0; i < input_Max_size; i++) arr[i] = (char *)malloc(sizeof(char) * variable_Max_size);
    for (i = 0; i < sum; i++) strcpy(arr[i], array[i]);
    dictOrder(arr, sum);                                             // sort all the variables by dictionary order
    for (i = 0; i < sum; i++) {                                        // loop over all the variables
        if (arr[i][0] >= 'a' && arr[i][0] <= 'z') {
            
            char *grad = autograd(root, arr[i]);                        // derivate 
            strcpy(temp, grad);
            simplify(grad);
            while(strcmp(temp, grad)) {
                strcpy(temp, grad);
                simplify(grad);                  // simplify until the expression cannnot be simplified by the two methods
            }
            for (j = 0; j < strlen(grad); j++) {
                if (grad[j] == '[') grad[j] = '(';
                if (grad[j] == ']') grad[j] = ')';                      // change [] to ()
            }
            printf("%s: %s\n", arr[i], grad);
        }
    }
    return 0;
}
