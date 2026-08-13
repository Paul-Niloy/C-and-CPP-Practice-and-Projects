#include<iostream>
using namespace std;
#include<vector>
int main()
{
vector<int>vec={1,2,3};
cout<<"size of the vector named vec = "<<vec.size()<<endl;
cout<<"value of index 1 of the vector named vec = "<<vec[1]<<"\n";//printing the value of index 1 of the vector, named "vec"
cout<<"all the values of the vector named vec : ";
for(int value : vec)//loop for prining each value of the vector "vec"
{
    cout<<value<<" ";
}cout<<endl;
cout<<"first value of the vector named vec = "<<vec.front()<<endl;
cout<<"Last value of the vector named vec = "<<vec.back()<<endl;
cout<<"value of index 2 of the vector named vec = "<<vec.at(2)<<endl;
vec.push_back(4);
vec.push_back(5);
cout<<"after push back in the vector named vec : ";
for(int value : vec)
{
    cout<<value<<" ";
}cout<<endl;
cout<<"after push back, size of the vector named vec = "<<vec.size()<<endl;
vec.pop_back();
cout<<"after pop back in the vector named vec : ";
for(int value : vec)
{
    cout<<value<<" ";
}cout<<endl;
cout<<"after pop back, size of the vector named vec = "<<vec.size()<<endl;
vector<int>vect(3,0);
cout<<"value of index 1 of the vector named vect = "<<vect[1]<<"\n";//here size of the vector "vect"=3 and value of each index of the vector is 0
vector<char>character;
cout<<"size of the vecor named character = "<<character.size()<<endl;
character.push_back('a');
character.push_back('b');
character.push_back('c');
cout<<"size of the array named character after push back= "<<character.size()<<endl;
cout<<"capacity of the vector named character after push back = "<<character.capacity()<<endl;
}