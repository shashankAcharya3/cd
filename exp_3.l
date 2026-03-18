%{
#include <stdio.h>
%}

%%
[0-9]+  {printf("NUMBER\n");}
[a-zA-Z]+  {printf("WORD\n");}
[a-z][a-z|0-9]+  {printf("IDENTIFIER %s\n",yytext);}
.  {printf("other\n");}
%%
int yywrap(){
return 1;
}
int main(){
yylex();
return 0;
}