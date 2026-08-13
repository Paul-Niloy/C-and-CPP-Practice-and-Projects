#include<iostream>
using namespace std;
int main()
{
    char character;
    cout<<"Please enter any character : ";
    cin>>character;
    character=tolower(character);
    if(character=='a'||character=='e'||character=='i'||character=='o'||character=='u')
        cout<<"The character is a vowel !"<<endl;
    else
        cout<<"The character is a consonant !"<<endl;

}
