#include <tree.h>
#include <strtab.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char nodeTypeStrings[32][15] = {"program", "declList", "decl", "varDecl",
                "typeSpecifier", "funDecl", "formalDeclList", "formalDecl",
                "funBody", "localDeclList", "statementList", "statement",
                "compoundStmt", "assignStmt", "condStmt", "loopStmt", "returnStmt",
                "expression", "relop", "addExpr", "addop", "term", "mulop", "factor",
                "funcCallExpr", "argList", "integer", "identifier", "var", "arrayDecl",
                "char", "funcTypeName"};
                
char opTypeStrings[10][3] = {"+", "-", "*", "/", "<", "<=", "==", ">=", ">", "!="};

char dataTypeStrings[3][5] = {"int", "char", "void"};


tree *maketree(int kind) {
  tree* newTree = (tree*)malloc(sizeof(tree));
  newTree->nodeKind = kind;
  newTree->numChildren = 0;
  newTree->parent = NULL;
  return newTree;
}

tree *maketreeWithVal(int kind, int val) {
  tree* newTree = (tree*)malloc(sizeof(tree));
  newTree->nodeKind = kind;
  newTree->numChildren = 0;
  newTree->val = val;
  newTree->parent = NULL;
  return newTree;
}

void addChild(tree *parent, tree *child) {
  if (child == NULL) return;
  child->parent = parent;
  parent->children[parent->numChildren] = child;
  parent->numChildren += 1;
}

void printAst(tree *root, int nestLevel) {
  for (int i = 1; i < nestLevel; ++i) printf("  "); //padding for tree structure
  
  char* kind = nodeTypeStrings[root->nodeKind];
  printf("%s", kind);
  
  if (!strcmp(kind, "relop") || !strcmp(kind, "addop") || !strcmp(kind, "mulop"))
    printf(",%s", opTypeStrings[root->val]);
  else if (!strcmp(kind, "integer"))
    printf(",%d", root->val);
  else if (!strcmp(kind, "typeSpecifier"))
    printf(",%s", dataTypeStrings[root->val]);
  else if (!strcmp(kind, "identifier"))
    printf(",%s", strTable[root->val].id);
  else if (!strcmp(kind, "char"))
    printf(",'%c'", root->val);
  
  
  
  printf("\n");
  for (int i = 0; i < root->numChildren; ++i) {
    printAst(root->children[i], nestLevel + 1);
  }
}
