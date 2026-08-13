#include<iostream>
using namespace std;
int main()
{
    int number,i,sum=0;
    cout<<"Please enter the number of total student: ";
    cin>>number;
    int student[number];
    for(i=1;i<=number;i++)
    {
        cout<<"Please enter the marks of student "<<i<<": ";
        cin>>student[i];
        sum=sum+student[i];
    }
    cout<<endl<<"Total marks = "<<sum<<endl<<endl;
    float avg=(float)sum/number;
    cout<<"Average mark = "<<avg<<endl<<endl;
    int maximum=student[1],minimum=student[1];
    for(i=2;i<=number;i++)
    {
        if(student[i]>maximum)
            maximum=student[i];
         if(student[i]<minimum)
            minimum=student[i];
    }cout<<"Maximum mark = "<<maximum<<endl<<endl;
    cout<<"Minimum mark = "<<minimum<<endl<<endl;
     for(i=1;i<=number;i++)
    {
        cout<<"mark of student "<<i<<": "<<student[i]<<endl;

    }
}
