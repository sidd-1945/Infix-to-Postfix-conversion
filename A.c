#include<stdio.h>
#define MAX 100

int top = -1;
char stack[MAX];
char postFix[MAX];
char infix[MAX];

void push(char input){
    top++;
    stack[top] = input;
}

char pop(){
    return stack[top--];
}

int precedence(char op){
    if(op == '^'){
        return 3;
    }else if(op == '*' || op == '/'){
        return 2;
    }else if(op == '+' || op == '-'){
        return 1;
    }else{
        return 0;
    }
}


int main(){
    printf("Enter infix expression: ");
    scanf("%s", infix);
    int i,j = 0;
    for(i = 0; infix[i] != '\0'; i++){
        if(infix[i] == '(' ){
            push(infix[i]);
        }else if((infix[i] >= 'a' && infix[i] <= 'z') ||
                 (infix[i] >= 'A' && infix[i] <= 'Z')){
            postFix[j] = infix[i];
            j++;
        }else if(infix[i] == ')'){
            while(top != -1 && stack[top] != '('){
                postFix[j] = pop();
                j++;
            }
            pop();
        }else if(infix[i] == '+' || infix[i] == '-' || infix[i] == '/' || infix[i] == '*' || infix[i] == '^'){
            while(top != -1 && precedence(stack[top]) > precedence(infix[i]) || precedence(stack[top]) == precedence(infix[i]) && infix[i] != '^'){
                postFix[j] = pop();
                j++;
            }
            push(infix[i]);    
        }
    }
    while (top != -1) {
        postFix[j] = pop();
        j++;
    }
    postFix[j] = '\0';
    printf("\nPostfix expression: %s", postFix);

    return 0;
}