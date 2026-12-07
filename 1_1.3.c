/*
 * Experiment No: 1.3
 * Subject: Data Structure (BE03000081)
 * Aim: Implement a program to convert infix notation to postfix notation using stack.
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char ch) {
    if (top < MAX - 1) {
        stack[++top] = ch;
    }
}

char pop() {
    if (top != -1) {
        return stack[top--];
    }
    return '\0';
}

char peek() {
    if (top != -1) {
        return stack[top];
    }
    return '\0';
}

int precedence(char op) {
    switch (op) {
        case '^':
            return 3;
        case '*':
        case '/':
        case '%':
            return 2;
        case '+':
        case '-':
            return 1;
        default:
            return 0;
    }
}

int isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' || ch == '^');
}

void infixToPostfix(const char* infix, char* postfix) {
    int j = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char symbol = infix[i];

        if (symbol == ' ') {
            continue;
        }

        // If operand, add directly to postfix output
        if (isalnum(symbol)) {
            postfix[j++] = symbol;
        }
        // If '(', push onto stack
        else if (symbol == '(') {
            push(symbol);
        }
        // If ')', pop until matching '(' is found
        else if (symbol == ')') {
            while (top != -1 && peek() != '(') {
                postfix[j++] = pop();
            }
            pop(); // Discard '('
        }
        // If operator, pop operators with >= precedence (right-associative '^' handled)
        else if (isOperator(symbol)) {
            while (top != -1 && peek() != '(' &&
                   (precedence(peek()) > precedence(symbol) ||
                    (precedence(peek()) == precedence(symbol) && symbol != '^'))) {
                postfix[j++] = pop();
            }
            push(symbol);
        }
    }

    // Pop remaining operators from stack
    while (top != -1) {
        postfix[j++] = pop();
    }

    postfix[j] = '\0';
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter an Infix expression (e.g., (A+B)*C-D/E): ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);

    printf("Infix Expression  : %s\n", infix);
    printf("Postfix Expression: %s\n", postfix);

    return 0;
}
