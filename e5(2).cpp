#include <iostream>
#include <string>
using namespace std;

int main(){
    string pro;
    char nont;
    cout<< "enter a product\t";
    cin>>pro;
    nont = pro[0];
    int arrow = pro.find("->");
    string rhs = pro.substr(arrow + 2);
    int pipe = rhs.find("|");
    string first = rhs.substr(0,pipe);
    string second = rhs.substr(pipe+1);
    cout<<"\n left recusion elimination \n";
    if(first[0] == nont){
        string alpha = first.substr(1);
        string beta = second;
        cout << nont << "->"<<beta << nont << "\n";
        cout << nont << "->" << alpha << nont << "' |e epsilon";
    }
    else{
        cout << "no left recursion found\n";
    }
    cout << "\n left factoring";
    if(first[0] == second [0]){
        char prefix = first [0];
        string beta1 = first.substr(1);
        string beta2 = second.substr(1);
        cout<<nont<<"->"<<prefix<<nont<<"\n";
        cout<<nont<<"->"<<beta1<<"1"<<beta2<<endl;
    }
    else{
        cout<<"no left factoring needed\n";
    }
    return 0;
}