#include <iostream>
#include <string>
#include <cctype>

struct Node
{
    std::string val;
    Node *left;
    Node *right;
    Node(std::string v) : val(v), left(nullptr), right(nullptr) {}
};

// Tokenizer
int pos = 0;
char peek(const std::string &s) { return (pos < s.size()) ? s[pos] : '\0'; }
void consume() { pos++; }

// Forward declarations
Node *parseExpr(const std::string &s);
Node *parsePow(const std::string &s);

// Number
Node *parseNumber(const std::string &s)
{
    std::string num;
    while (isdigit(peek(s)))
    {
        num += peek(s);
        consume();
    }
    return new Node(num);
}

// Right-associative parser for ^
Node *parsePow(const std::string &s)
{
    Node *left = parseNumber(s);
    if (peek(s) == '^')
    {
        consume();
        Node *right = parsePow(s); // right recursion → right-associative
        Node *node = new Node("^");
        node->left = left;
        node->right = right;
        return node;
    }
    return left;
}

// Left-associative parser for + (recursive version)
Node *parseExprHelper(const std::string &s, Node *left)
{
    if (peek(s) == '+')
    {
        consume();
        Node *right = parsePow(s);
        Node *node = new Node("+");
        node->left = left;
        node->right = right;
        // Devam eden + işlemleri için recursive çağrı
        return parseExprHelper(s, node);
    }
    return left;
}

Node *parseExpr(const std::string &s)
{
    Node *left = parsePow(s);
    return parseExprHelper(s, left);
}

// AST print
void printAST(Node *node, int depth = 0)
{
    if (!node)
        return;
    for (int i = 0; i < depth; i++)
        std::cout << "  ";
    std::cout << node->val << "\n";
    printAST(node->left, depth + 1);
    printAST(node->right, depth + 1);
}

int main()
{
    std::string expr = "2^3^4+5+6";
    Node *ast = parseExpr(expr);
    printAST(ast);
    return 0;
}
