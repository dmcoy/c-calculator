#include <math.h>
#include <stdbool.h>
#include <stdio.h>

bool calculate(double left, char op, double right, double *result);

#define LINE_SIZE 128

int main(void) {
    printf("Hello, Calculator!\n");

    double left;
    double right;
    char op;
    char line[LINE_SIZE];

    while (true) {
        // prompt user for the equation
        printf("Enter an equation\n> ");
        if (fgets(line, LINE_SIZE - 1, stdin) == NULL) {
            return 1;
        }
        if (line[0] == 'q' || line[0] == 'Q') {
            printf("Goodbye!\n");
            return 0;
        }
        if (sscanf(line, "%lf %c%lf", &left, &op, &right) != 3) {
            printf("Could not parse equation. Try again\n");
            continue;
        }
        double result;
        if (calculate(left, op, right, &result)) {
            printf("= %g\n", result);
        }
    }
}

bool calculate(double left, char op, double right, double *result) {
    switch (op) {
        case '+':
            *result = left + right;
            return true;
        case '-':
            *result = left - right;
            return true;
        case '*':
            *result = left * right;
            return true;
        case '/':
            if (right != 0) {
                *result = left / right;
                return true;
            } else {
                fprintf(stderr, "You cannot divide a number by 0\n");
                return false;
            }
        case '^':
            *result = pow(left, right);
            return true;
        default:
            fprintf(stderr, "%c is an invalid operator\n", op);
            return false;
        }
}
