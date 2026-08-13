#include<iostream>
using namespace std;
int main()
{
    char ch;
    cout<<"Please enter a character: ";
    cin>>ch;
    ch=tolower(ch);
    switch(ch)
    {
    case 'a':
        cout<<"This is a vowel."<<endl;
        break;
        case 'e':
        cout<<"This is a vowel."<<endl;
        break;
        case 'i':
        cout<<"This is a vowel."<<endl;
        break;
        case 'o':
        cout<<"This is a vowel."<<endl;
        break;
        case 'u':
        cout<<"This is a vowel."<<endl;
        break;
        default:
            cout<<"This is a consonant."<<endl;
    }

}
