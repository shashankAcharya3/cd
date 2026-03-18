%{
#include "calc.tab.h"
#include <stdio.h>
%}
%%
[0-9]+   {yylval = atoi(yytext); return NUMBER;}
[+\-*/()]   {return yytext[0];}
[\t]   {/* ignore whitespace */}
\n   {return '\n';}
.   {printf("Invalid character:%s\n",yytext);}
%%
int yywrap(){
return 1;
}