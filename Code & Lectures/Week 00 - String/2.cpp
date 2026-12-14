#include <iostream>
using namespace std;
#include <string>
#include <cctype>
int main(){

    string roll = "25K0064";

    int digit;
    string area;

    for (int i = 0; i < roll.length(); i++)
    {
        if(isdigit(roll[i])){
            digit+=roll[i];
        }

        else if(isalpha(roll[i])){
            area+=roll[i];
        }
    }
    
    cout<<"Digit: "<<digit<<endl;
    cout<<"area: "<<area<<endl;

    //better approch

    string yearS;
    char country;
    string rollnoS;

    yearS=roll.substr(0,2);
    country=roll[2];
    rollnoS=roll.substr(3); // 3->end

    //converting data type

    int year=stoi(yearS);    //header is string
    int rollno=stoi(rollnoS);


    cout<<year<<endl;
    cout<<country<<endl;
    cout<<rollno<<endl;

    

}