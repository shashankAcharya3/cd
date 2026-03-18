#include <string.h>
#include <iostream>
using namespace std;
int main(){
    string A, alpha, beta;
    cout<< "Enter non terminal:\n";
    cin>>A;
    cout<<"enter alpha\n";
    cin>>alpha;
    cout<<"enter beta\n";
    cin>>beta;
    cout<<A<<"-->"<<alpha<<A<<"\n";
    cout<<A<<"-->"<<beta<<A<<"|E \n";
    return 0;
}