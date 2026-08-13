#include<iostream>
#include<iomanip>
using namespace std;
int main()
{
    double cel,fah;
    cout<<"Enter the fahrenheit temperature : ";
    cin>>fah;
    cel=(fah-32)/1.8;
    cout<<fixed;
    cout<<setprecision(2);
    cout<<"Celcius : "<<cel<<endl;
}
