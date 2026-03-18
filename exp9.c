#include <stdio.h>
#include <string.h>

int k = 0, z = 0, i = 0, j = 0, l = 0;
char a[16], ac[20], stk[15], act[10];

void check();

int main() {
    puts("GRAMMAR is:\n E->E+E \n E->E*E \n E->(E) \n E->id");
    puts("Enter input string: ");
    scanf("%s", a);
    
    l = strlen(a);
    strcpy(act, "SHIFT->");
    
    puts("\nStack \t\t Input \t\t Action");
    printf("$\t\t%s$\t\t", a);
    
    for(k = 0, i = 0; j < l; k++, i++, j++) {
        if(a[j] == 'i' && a[j+1] == 'd') {
            stk[i] = a[j];
            stk[i+1] = a[j+1];
            stk[i+2] = '\0';
            a[j] = ' ';
            a[j+1] = ' ';
            printf("\n$%s\t\t%s$\t\t%sid", stk, a, act);
            check();
        } else {
            stk[i] = a[j];
            stk[i+1] = '\0';
            a[j] = ' ';
            printf("\n$%s\t\t%s$\t\t%ssymbol", stk, a, act);
            check();
        }
    }
                                                                 // Final check for the remaining stack
    check();
    
    if(stk[0] == 'E' && stk[1] == '\0')
        printf("\n\nSUCCESS: String Accepted\n");
    else
        printf("\n\nREJECTED: String Not Accepted\n");
        
    return 0;
}

void check() {
    strcpy(ac, "REDUCE TO E");
    
    for(z = 0; z < strlen(stk); z++) {
        // Reduce id to E
        if(stk[z] == 'i' && stk[z+1] == 'd') {
            stk[z] = 'E';
            stk[z+1] = '\0';
            printf("\n$%s\t\t%s$\t\t%s", stk, a, ac);
            j++; // Skip the 'd' in 'id'
        }
    }
    
    for(z = 0; z < strlen(stk); z++) {
        // Reduce E+E to E
        if(stk[z] == 'E' && stk[z+1] == '+' && stk[z+2] == 'E') {
            stk[z] = 'E';
            stk[z+1] = '\0';
            stk[z+2] = '\0';
            printf("\n$%s\t\t%s$\t\t%s", stk, a, ac);
            i = i - 2;
        }
        // Reduce E*E to E
        if(stk[z] == 'E' && stk[z+1] == '*' && stk[z+2] == 'E') {
            stk[z] = 'E';
            stk[z+1] = '\0';
            stk[z+2] = '\0';
            printf("\n$%s\t\t%s$\t\t%s", stk, a, ac);
            i = i - 2;
        }
        // Reduce (E) to E
        if(stk[z] == '(' && stk[z+1] == 'E' && stk[z+2] == ')') {
            stk[z] = 'E';
            stk[z+1] = '\0';
            stk[z+2] = '\0';
            printf("\n$%s\t\t%s$\t\t%s", stk, a, ac);
            i = i - 2;
        }
    }
}