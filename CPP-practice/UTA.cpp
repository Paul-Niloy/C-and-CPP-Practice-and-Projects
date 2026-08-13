#include<bits/stdc++.h>
using namespace std;
int main(){
int num;
cin>>num;
vector<int>vec(num);
for(int i=0;i<num;i++){
    cin>>vec[i];
}
sort(vec.begin(),vec.end());
int position=1;
int count=0;
int i=0;
while(i<num){
if(vec[i]>=position){
    count++;
    position++;
    i++;
}
    else
      i++;
}
   cout<<count<<endl;
}