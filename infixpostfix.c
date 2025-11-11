#include <stdio.h>
#include <ctype.h>   // for isalpha(), isdigit()
#include <stdlib.h>  // for exit()
#include <string.h>  // for strlen()

#define MAX 100

// ---------- Stack for characters (operators) ----------
char opStack[MAX];
int topOp = -1;

void pushOp(char c) {
    if (topOp == MAX - 1)
        printf("Operator Stack Overflow!\n");
    else
        opStack[++topOp] = c;
}

char popOp() {
    if (topOp == -1)
        return -1;
    else
        return opStack[topOp--];
}

int precedence(char c) {
    if (c == '^')
        return 3;
    else if (c == '*' || c == '/')
        return 2;
    else if (c == '+' || c == '-')
        return 1;
    else
        return 0;
}

// ---------- Infix to Postfix Conversion ----------
void infixToPostfix(char *infix, char *postfix) {
    char *p = infix;
    int k = 0;
    char x;

    while (*p != '\0') {
        if (isalnum(*p)) {   // Operand → directly to output
            postfix[k++] = *p;
        } 
        else if (*p == '(') {
            pushOp(*p);
        } 
        else if (*p == ')') {
            while ((x = popOp()) != '(')
                postfix[k++] = x;
        } 
        else { // Operator
            while (precedence(opStack[topOp]) >= precedence(*p))
                postfix[k++] = popOp();
            pushOp(*p);
        }
        p++;
    }

    // Pop remaining operators
    while (topOp != -1)
        postfix[k++] = popOp();

    postfix[k] = '\0';
}

// ---------- Stack for integers (evaluation) ----------
int valStack[MAX];
int topVal = -1;

void pushVal(int x) {
    if (topVal == MAX - 1)
        printf("Value Stack Overflow!\n");
    else
        valStack[++topVal] = x;
}

int popVal() {
    if (topVal == -1)
        printf("Value Stack Underflow!\n");
    else
        return valStack[topVal--];
    return 0;
}

// ---------- Postfix Evaluation ----------
int evaluatePostfix(char *postfix) {
    int i;
    for (i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];

        if (isdigit(c)) {
            pushVal(c - '0');   // Convert char → int
        } else {
            int a = popVal();
            int b = popVal();
            switch (c) {
                case '+': pushVal(b + a); break;
                case '-': pushVal(b - a); break;
                case '*': pushVal(b * a); break;
                case '/': pushVal(b / a); break;
                case '^': {
                    int res = 1;
                    for (int j = 0; j < a; j++)
                        res *= b;
                    pushVal(res);
                    break;
                }
            }
        }
    }
    return popVal();
}

// ---------- Main Function ----------
int main() {
    char infix[100], postfix[100];

    printf("Enter Infix Expression: ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);
    printf("Postfix Expression: %s\n", postfix);

    // Check if numeric (for evaluation)
    int numeric = 1;
    for (int i = 0; postfix[i] != '\0'; i++) {
        if (!isdigit(postfix[i]) && postfix[i] != '+' && postfix[i] != '-' &&
            postfix[i] != '*' && postfix[i] != '/' && postfix[i] != '^') {
            numeric = 0;
            break;
        }
    }

    if (numeric) {
        int result = evaluatePostfix(postfix);
        printf("Evaluated Result: %d\n", result);
    } else {
        printf("Expression contains variables — cannot evaluate numerically.\n");
    }

    return 0;
}
