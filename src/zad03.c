#include <stdio.h>

typedef enum {
    NODE_VALUE,
    NODE_EXPRESSION
} NodeType;

typedef struct Node Node;

typedef struct Expression {
    char operator;
    Node *left;
    Node *right;
} Expression;

typedef union {
    float value;
    Expression expression;
} NodeData;

struct Node {
    NodeType type;
    NodeData data;
};

float add(float a, float b) { return a + b; }
float subtract(float a, float b) { return a - b; }
float multiply(float a, float b) { return a * b; }
float divide(float a, float b) { return a / b; }

float calculate_operation(char operator, float left, float right) {
    switch (operator) {
    case '+': return add(left, right);
    case '-': return subtract(left, right);
    case '*': return multiply(left, right);
    default:  return divide(left, right);
    }
}

float calculate_node(const Node *node) {
    switch (node->type) {
    case NODE_VALUE:
        return node->data.value;
    case NODE_EXPRESSION:
        return calculate_operation(node->data.expression.operator,
                                   calculate_node(node->data.expression.left),
                                   calculate_node(node->data.expression.right));
    }
    return 0.0f;
}

int main(void) {
    /* 2 * (4 + 3) */
    Node two   = { NODE_VALUE, { .value = 2.0f } };
    Node four  = { NODE_VALUE, { .value = 4.0f } };
    Node three = { NODE_VALUE, { .value = 3.0f } };
    Node sum   = { NODE_EXPRESSION, { .expression = { '+', &four, &three } } };
    Node prod  = { NODE_EXPRESSION, { .expression = { '*', &two, &sum } } };
    printf("result: %.4f\n", calculate_node(&prod));

    /* (7 - 1) / 2 */
    Node seven = { NODE_VALUE, { .value = 7.0f } };
    Node one   = { NODE_VALUE, { .value = 1.0f } };
    Node diff  = { NODE_EXPRESSION, { .expression = { '-', &seven, &one } } };
    Node quot  = { NODE_EXPRESSION, { .expression = { '/', &diff, &two } } };
    printf("result: %.4f\n", calculate_node(&quot));

    return 0;
}