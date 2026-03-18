%{
#include <stdio.h>
%}
%%
"if"|"else"|"while"|"true"|"false"  {printf("KEYWORD\n");}
"+"|"-"|"*"|"/"|"="  {printf("arithmetic operation\n");"}
">"|"<"|">="|"<="|"=="  {printf("relational operation\n");}
";"  {printf("semicoln\n");}
[0-9]+  {printf("numbers\n");}
[a-zA-Z]+  {printf("word\n");}
[a-zA-Z][a-zA-Z0-9]*  {printf("identifier\n");}
^#. {printf("%s its a preprocessor\n",yytext);}
.
%%
int yywrap(){
return 1;
}
int main(){
yylex();
return 0;
}