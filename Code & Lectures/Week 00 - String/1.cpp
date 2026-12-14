#include <iostream>
#include <string>
using namespace std;

int main(){
    string name="Sarim Ansari";
    cout<<name<<endl;

    string reverse;
    //reversing
    for(int i=name.length()-1; i>=0; i--){
        reverse+=name[i];
    }
    cout<<endl;
    cout<<"Reverse name:"<<reverse<<endl;

    //.substr(starting index, no. of character)
    string firstName= name.substr(0,5);
    string lastName=name.substr(6);

    cout<<"First: "<<firstName<<endl;
    cout<<"Last: "<<lastName<<endl;

    cout<<"Find 'n': "<<name.find('n')<<endl;

    

}