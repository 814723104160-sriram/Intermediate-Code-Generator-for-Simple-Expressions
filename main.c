#include <stdio.h>
#include <ctype.h>
#include <string.h>

char expr[100];
int tempCount = 1;

// Generate temporary variable name (t1, t2, ...)
void newTemp(char *temp) {
    sprintf(temp, "t%d", tempCount++);
}

// Operator precedence
int precedence(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

// Generate Three-Address Code
void generateTAC() {
    char opStack[50];
    char valStack[50][10];
    int topOp = -1, topVal = -1;

    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];

        if (ch == ' ') continue;

        // If character is operand
        if (isalnum(ch)) {
            char s[2] = {ch, '\0'};
            strcpy(valStack[++topVal], s);
        }

        // If operator
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            while (topOp != -1 &&
                   precedence(opStack[topOp]) >= precedence(ch)) {

                char temp[10];
                newTemp(temp);

                printf("%s = %s %c %s\n",
                       temp,
                       valStack[topVal - 1],
                       opStack[topOp],
                       valStack[topVal]);

                strcpy(valStack[topVal - 1], temp);
                topVal--;
                topOp--;
            }
            opStack[++topOp] = ch;
        }

        // If '('
        else if (ch == '(') {
            opStack[++topOp] = ch;
        }

        // If ')'
        else if (ch == ')') {
            while (topOp != -1 && opStack[topOp] != '(') {

                char temp[10];
                newTemp(temp);

                printf("%s = %s %c %s\n",
                       temp,
                       valStack[topVal - 1],
                       opStack[topOp],
                       valStack[topVal]);

                strcpy(valStack[topVal - 1], temp);
                topVal--;
                topOp--;
            }
            topOp--;  // pop '('
        }
    }

    // Process remaining operators
    while (topOp != -1) {
        char temp[10];
        newTemp(temp);

        printf("%s = %s %c %s\n",
               temp,
               valStack[topVal - 1],
               opStack[topOp],
               valStack[topVal]);

        strcpy(valStack[topVal - 1], temp);
        topVal--;
        topOp--;
    }

    // Final result
    printf("result = %s\n", valStack[topVal]);
}

int main() {
    printf("Enter an arithmetic expression: ");
    scanf("%s", expr);

    printf("\nThree Address Code:\n");
    generateTAC();

    return 0;
}
